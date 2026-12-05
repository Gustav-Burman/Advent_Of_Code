#include <iostream>
#include <fstream>
#include <string>
#include <vector>


int S32_MAX = 2147483647;


std::string loadData(const std::string& path, char delimiter = ',')
{
	std::ifstream inf{ path };
	if (!inf)
	{
		std::cerr << "Unable to open file for reading\n";
		return "";
	}
	std::string strInput{};
	std::string temp{};
	while (std::getline(inf, temp))
	{
		strInput += temp;
		if (delimiter != '\0')
			strInput += delimiter;
	}
	return strInput;
}

std::vector<std::string> split(std::string& s, const std::string& delimiter)
{
	std::vector<std::string> tokens;
	size_t pos{ 0 };
	std::string token;
	while ((pos = s.find(delimiter)) != std::string::npos)
	{
		token = s.substr(0, pos);
		tokens.emplace_back(token);
		s.erase(0, pos + delimiter.length());
	}
	return tokens;
}

std::vector<int> stringToInt(std::vector<std::string> sVec)
{
	std::vector<int> iVec;
	for (auto& entry : sVec)
	{
		iVec.emplace_back(std::stoi(entry));
	}
	return iVec;
}
