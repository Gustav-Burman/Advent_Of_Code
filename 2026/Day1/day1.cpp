#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include "../utils/utils.h"



int main()
{
	std::string input = loadData("2026/Day1/input.txt");
	if (input == "")
	{
		return 0;
	}

	std::vector<std::string> inputString = split(input, ",");
	std::vector<int> inputInt = stringToInt(inputString);

	std::map<int, int> valueCounter;
	std::map<int, int> threeLargest;
	for (auto& key : inputInt)
	{
		valueCounter[key]++;
	}

	int resultLargest = 1;
	int resultLowest = 1;
	for (size_t i = 0; i < 3; i++)
	{
		int largestCount = 0;
		int keyOfLargestValue = 0;
		int lowestCount = S32_MAX;
		int keyOfLowestValue = 0;

		std::map<int, int>::iterator currentEntry;
		for (currentEntry = valueCounter.begin();
			 currentEntry != valueCounter.end();
			 ++currentEntry)
		{
			if (largestCount < currentEntry->second)
			{
				largestCount = currentEntry->second;
				keyOfLargestValue = currentEntry->first;
			}
			if (lowestCount > currentEntry->second)
			{
				lowestCount = currentEntry->second;
				keyOfLowestValue = currentEntry->first;
			}
			
		}
		valueCounter.erase(keyOfLargestValue);
		valueCounter.erase(keyOfLowestValue);

		resultLargest *= keyOfLargestValue;
		resultLowest *= keyOfLowestValue;
	}

	std::cout << "Product of largest values: " << resultLargest << std::endl;
	std::cout << "Product of lowest values: " << resultLowest << std::endl;
	return 0;
}
