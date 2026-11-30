#include <iostream>
#include <fstream>
#include <string>
#include <unordered_set>
#include <vector>
#include <algorithm>
#include <cctype>

struct Fusion
{
    std::string material1;
    std::string material2;
    std::string result;
    std::string originalLine;
};

// Remove leading and trailing whitespace
std::string Trim(const std::string& text)
{
    size_t start = text.find_first_not_of(" \t\r\n");

    if (start == std::string::npos)
    {
        return "";
    }

    size_t end = text.find_last_not_of(" \t\r\n");

    return text.substr(start, end - start + 1);
}

// Convert a string to lowercase
std::string ToLower(std::string text)
{
    std::transform(text.begin(), text.end(), text.begin(),
        [](unsigned char c)
        {
            return std::tolower(c);
        });

    return text;
}

// Trim whitespace and convert to lowercase
std::string Normalize(const std::string& text)
{
    return ToLower(Trim(text));
}

// Check if both fusion materials exist in a collection
bool CanFuse(const Fusion& fusion, const std::unordered_set<std::string>& cards)
{
    return cards.find(fusion.material1) != cards.end() &&
           cards.find(fusion.material2) != cards.end();
}

int main(int argc, char* argv[])
{
    // Verify that three arguments were provided
    if (argc != 4)
    {
        std::cerr << "Usage: " << argv[0]
                  << " <input_file> <terms_file> <output_file>\n";
        return 1;
    }

    // Open input files
    std::ifstream inputFile(argv[1]);
    std::ifstream termsFile(argv[2]);

    if (!inputFile.is_open() || !termsFile.is_open())
    {
        std::cerr << "Failed to open input or terms file.\n";
        return 1;
    }

    // Store unique card names from the original deck
    std::unordered_set<std::string> cards;

    std::string line;
    const std::string delimiter = " - ";

    // Read card names from the terms file
    while (std::getline(termsFile, line))
    {
        size_t start = line.find(delimiter);

        if (start == std::string::npos)
        {
            continue;
        }

        start += delimiter.size();

        size_t end = line.find(delimiter, start);

        if (end == std::string::npos)
        {
            continue;
        }

        std::string name = Normalize(line.substr(start, end - start));

        if (!name.empty())
        {
            cards.insert(name);
        }
    }

    // Store all fusion recipes
    std::vector<Fusion> fusions;

    // Read the fusion database
    while (std::getline(inputFile, line))
    {
        // Find the final equals sign
        size_t equals = line.rfind('=');

        if (equals == std::string::npos)
        {
            continue;
        }

        // Extract everything before the equals sign
        std::string materials = line.substr(0, equals);

        // Find the separator between the two materials
        size_t plus = materials.find(" + ");

        if (plus == std::string::npos)
        {
            continue;
        }

        // Extract and normalize the materials and result
        Fusion fusion;

        fusion.material1 = Normalize(materials.substr(0, plus));
        fusion.material2 = Normalize(materials.substr(plus + 3));
        fusion.result = Normalize(line.substr(equals + 1));
        fusion.originalLine = line;

        if (fusion.material1.empty() || fusion.material2.empty() ||
            fusion.result.empty())
        {
            continue;
        }

        fusions.push_back(fusion);
    }

    // Open output file
    std::ofstream outputFile(argv[3]);

    if (!outputFile.is_open())
    {
        std::cerr << "Failed to open output file.\n";
        return 1;
    }

    // Track which fusion recipes have already been written
    std::vector<bool> written(fusions.size(), false);

    // Start with a copy of the original deck
    std::unordered_set<std::string> expandedCards = cards;

    size_t pass = 0;
    size_t totalFusionCount = 0;

    // Continue until no additional fusions are found
    while (true)
    {
        // Store the expanded collection for the next pass
        std::unordered_set<std::string> nextCards = expandedCards;

        size_t fusionCount = 0;

        for (size_t i = 0; i < fusions.size(); ++i)
        {
            // Skip fusions that have already been written
            if (written[i])
            {
                continue;
            }

            const Fusion& fusion = fusions[i];

            if (CanFuse(fusion, expandedCards))
            {
                // Separate each pass with a horizontal line
                if (fusionCount == 0 && pass > 0)
                {
                    outputFile << std::string(81, '-') << '\n';
                }

                outputFile << fusion.originalLine << '\n';

                written[i] = true;

                // Make the resulting card available for the next pass
                nextCards.insert(fusion.result);

                ++fusionCount;
            }
        }

        // Stop when no additional fusions are found
        if (fusionCount == 0)
        {
            break;
        }

        ++pass;
        totalFusionCount += fusionCount;

        // Update the available cards for the next pass
        expandedCards.swap(nextCards);

        std::cout << "Pass " << pass << ": " << fusionCount << " fusions\n";
    }

    // Display statistics
    std::cout << "Original unique cards: " << cards.size() << '\n';
    std::cout << "Expanded unique cards: " << expandedCards.size() << '\n';
    std::cout << "New cards from fusions: "
              << expandedCards.size() - cards.size() << '\n';
    std::cout << "Total passes: " << pass << '\n';
    std::cout << "Total fusions: " << totalFusionCount << '\n';

    return 0;
}
