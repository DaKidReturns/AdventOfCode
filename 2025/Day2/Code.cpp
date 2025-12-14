#include<iostream>
#include<fstream>
#include<vector>
#include<string>

typedef unsigned long long int ulli;

std::vector<std::pair<ulli, ulli>>rangeList{};

void addRange(ulli start, ulli end)
{
    bool addRange = true;
    for(auto intervalPtr = rangeList.begin(); intervalPtr!=rangeList.end(); intervalPtr++)
    {
        // check if range overlap
        if(start > intervalPtr->first && start < intervalPtr->second)
        {
            intervalPtr->second = end;
            addRange = false;
            break;
        }
        if (end > intervalPtr->first && end < intervalPtr->second)
        {
            intervalPtr->first = start;
            addRange = false;
            break;
        }
    }
    if(addRange)
    {
        std::cout<<"Adding range ("<<start<<","<<end<<")"<<std::endl;
    }
        rangeList.push_back(std::pair<ulli,ulli>{start,end});
}

ulli sumofInvalidPart2(ulli start, ulli end)
{
    ulli sum = 0;
    for(ulli i=start ; i<=end; i++)
    {
        // logic
        if(i < 10 )
            continue;

        std::string num = std::to_string(i);
        std::string testNum = std::string(num + num);

        if(testNum.find(num, 1) != num.length())
        {
            std::cout<<"Invalid :" <<i <<std::endl;
            sum+= i;
        }
    }
    return sum;
}

ulli sumOfInvalid(ulli start, ulli end)
{
    ulli sum = 0;
    for(ulli i=start ; i<=end; i++)
    {
        // logic
        if(i < 10 )
            continue;
        std::string num = std::to_string(i);
        if((num.length() & 1) == 1)
        {
            continue;
        }
        ulli num_half_len = num.length() / 2;

        std::string num1half = num.substr(0,num_half_len);
        std::string num2half = num.substr(num_half_len);
        // std::cout << "Num : "<<num <<" Num 1 half: "<<num1half << " Num2 half: "<<num2half<<std::endl;
        if(num1half.compare(num2half) == 0)
        {
            // std::cout<<"Invalid :" <<i <<std::endl;
            sum+= i;
        }
    }
    return sum;
}

int main(int argc, char* argv[]) {
    // Check if the correct number of arguments is provided
    // argv[0] is always the program name, so we expect at least two arguments:
    // the program name and the filename.
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <filename>" << std::endl;
        return 1; // Indicate an error
    }

    // The filename is the second argument (index 1 in argv)
    std::string filename = argv[1];

    // Open the file for reading
    std::ifstream inputFile(filename);

    // Check if the file was opened successfully
    if (!inputFile.is_open()) {
        std::cerr << "Error: Could not open file '" << filename << "'" << std::endl;
        return 1; // Indicate an error
    }

    // Read the file content line by line
    std::string line;

    ulli part1Answer = 0;
    ulli part2Answer = 0;
    while (std::getline(inputFile, line, ',')) 
    {
        int seperatorIndex = line.find('-',1); // to handle negative numbers
        line[seperatorIndex] = '\0';
        ulli start = atoll(line.c_str());
        ulli end = atoll (&line.c_str()[seperatorIndex+1]);
        // std::cout << start << '-'<< end<<std::endl;
        addRange(start,end);
    }
    for(auto intervalPtr = rangeList.begin(); intervalPtr!=rangeList.end(); intervalPtr++){
        part1Answer += sumOfInvalid(intervalPtr->first,intervalPtr->second);
        part2Answer += sumofInvalidPart2(intervalPtr->first,intervalPtr->second);
    }

    // Close the file (optional, as std::ifstream destructor handles it)
    inputFile.close();
    std::cout<< "Part1 answer: "<<part1Answer<<std::endl;
    //18700015741 is correct

    std::cout<< "Part2 answer: "<<part2Answer<<std::endl;
    //191081339883 is too high
    return 0; // Indicate successful execution
}