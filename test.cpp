#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <cmath>

int CountExperimentFiles()
{
    int count = 0;
    while (true)
    {
        std::string filename = "Experiment" + std::to_string(count + 1) + ".txt";
        std::ifstream file(filename);
        if (!file.is_open())
        {
            break;
        }
        file.close();
        ++count;
    }
    return count;
}

// Function to read one file and accumulate data into sums & counts vectors
bool ProcessExperimentFile(
    const std::string &filename,
    std::vector<double> &sums,
    std::vector<int> &counts)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open file '" << filename << "'\n";
        return false;
    }

    std::string line;
    while (std::getline(file, line))
    {
        if (line.empty())
            continue;

        std::stringstream ss(line);
        std::string timeStr, tempStr;

        // Split by space (files use space, not comma!)
        if (!(ss >> timeStr >> tempStr))
        {
            std::cerr << "Warning: Skipping invalid line in '" << filename << "': " << line << "\n";
            continue;
        }

        double time, temp;
        try
        {
            time = std::stod(timeStr);
            temp = std::stod(tempStr);
        }
        catch (const std::exception &e)
        {
            std::cerr << "Warning: Invalid number in '" << filename << "': " << line << "\n";
            continue;
        }

        // Convert time to index (0.0 → 0, 0.1 → 1, 0.2 → 2, ...)
        // Add small epsilon to avoid floating-point rounding errors
        long index = static_cast<long>((time + 1e-9) * 10.0);

        if (index < 0)
        {
            std::cerr << "Warning: Negative time in '" << filename << "': " << time << "\n";
            continue;
        }

        // Resize vectors if needed
        if (static_cast<size_t>(index) >= sums.size())
        {
            sums.resize(index + 1, 0.0);
            counts.resize(index + 1, 0);
        }

        sums[index] += temp;
        counts[index] += 1;
    }

    file.close();
    return true;
}

// Function to write the final averaged data to output file
void WriteOutputFile(
    const std::vector<double> &sums,
    const std::vector<int> &counts)
{
    std::ofstream outFile("AveragedData.csv");
    if (!outFile.is_open())
    {
        std::cerr << "Error: Could not create output file 'AveragedData.csv'\n";
        return;
    }

    outFile << "Time,AverageTemperature,Count\n";
    for (size_t i = 0; i < sums.size(); ++i)
    {
        if (counts[i] > 0)
        {
            double avg = sums[i] / static_cast<double>(counts[i]);
            double time = static_cast<double>(i) * 0.1;
            outFile << time << "," << avg << "," << counts[i] << "\n";
        }
    }
    outFile.close();
    std::cout << "Output written to 'AveragedData.csv'\n";
}

// Main function
int main()
{
    std::cout << "=== ELEC362 Scientific Data Averager ===\n";

    // Step 1: Count how many Experiment files exist
    int numFiles = CountExperimentFiles();
    if (numFiles == 0)
    {
        std::cerr << "Error: No Experiment1.txt file found. Place your data files in the same folder as the executable.\n";
        return 1;
    }
    std::cout << "Found " << numFiles << " Experiment file(s).\n";

    // Step 2: Prepare accumulators
    std::vector<double> sums;
    std::vector<int> counts;

    // Step 3: Process each file
    bool allSuccess = true;
    for (int i = 1; i <= numFiles; ++i)
    {
        std::string filename = "Experiment" + std::to_string(i) + ".txt";
        std::cout << "Processing " << filename << "...\n";
        if (!ProcessExperimentFile(filename, sums, counts))
        {
            allSuccess = false;
        }
    }

    if (!allSuccess)
    {
        std::cout << "Note: Some files had issues, but processing continued.\n";
    }

    // Step 4: Write output
    WriteOutputFile(sums, counts);

    std::cout << "Program finished successfully.\n";
    return 0;
}