#include <iostream>
#include <string>
#include <map>
#include <algorithm>
#include "../utils/utils.h"

const int MAX_DISTANCE = 6;
const std::map<char, int> c2p{
    { 'r', 1 },
    { 'o', 2 },
    { 'y', 3 },
    { 'g', 4 },
    { 'b', 5 },
    { 'v', 6 }
};


int calculateTravelDistance(std::string& travelSequence)
{
    char lastPosition{ 'r' };
    int distance = 0;

    for (std::string::iterator it = travelSequence.begin(); it != travelSequence.end(); ++it)
    {
        if (c2p.at(*it) > c2p.at(lastPosition))
            distance += (c2p.at(*it) - c2p.at(lastPosition));
        else
            distance += MAX_DISTANCE + c2p.at(*it) - c2p.at(lastPosition);

        lastPosition = *it;
    }
    return distance;
}


int main()
{
    std::string travelSequence{ loadData("2026/Day2/input.txt", '\0') };
    std::cout << "Distance travelled: " << calculateTravelDistance(travelSequence) << std::endl;

    const std::map<char, int> optimalOrder{
        { 'r', 0 },
        { 'v', 1 },
        { 'b', 2 },
        { 'g', 3 },
        { 'y', 4 },
        { 'o', 5 }
    };

    std::sort(travelSequence.begin(),
        travelSequence.end(),
        [&optimalOrder](char a, char b)
        {
            return optimalOrder.at(a) < optimalOrder.at(b);
        });
    std::cout << "Distance travelled 2: " << calculateTravelDistance(travelSequence) << std::endl;

    return 0;
}