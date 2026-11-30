#include <iostream>
#include <fstream>
#include <string>
#include <unordered_set>
#include <algorithm>
#include <cctype>

// Remove leading and trailing whitespace
std::string Trim(const std::string& text)
{
    size_t start = text.find_first_not_of(" \t\r\n");

    if (start == std::string::npos)
        return "";

    size_t end = text.find_last_not_of(" \t\r\n");

    return text.substr(start, end - start + 1);
}

// Convert a string to lowercase
std::string ToLower(std::string text)
{
    std::transform(
        text.begin(),
        text.end(),
        text.begin(),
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

    // Store unique card names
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

        // Extract and normalize the card name
        std::string name = Normalize(line.substr(start, end - start));

        if (!name.empty())
        {
            cards.insert(name);
        }
    }

    // Open output file
    std::ofstream outputFile(argv[3]);

    if (!outputFile.is_open())
    {
        std::cerr << "Failed to open output file.\n";
        return 1;
    }

    size_t fusionCount = 0;

    // Read each fusion combination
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

        // Find the separator between the two cards
        size_t plus = materials.find(" + ");

        if (plus == std::string::npos)
        {
            continue;
        }

        // Extract and normalize both card names
        std::string material1 = Normalize(materials.substr(0, plus));

        std::string material2 = Normalize(materials.substr(plus + 3));

        // Check if both cards exist in the deck
        if (cards.find(material1) != cards.end() && cards.find(material2) != cards.end())
        {
            // Write the entire original fusion line
            outputFile << line << '\n';

            ++fusionCount;
        }
    }

    std::cout << "Loaded " << cards.size() << " unique cards.\n";

    std::cout << "Found " << fusionCount << " possible fusion combinations.\n";

    return 0;
}