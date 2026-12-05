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

std::vector<std::string> split(std::string& s, const std::string& delimiter = ",")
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

// Class Definitions
class Accumulator
{
public:
	void operator() (int value) { m_counter += value; }
	void reset() { m_counter = 0; }
	friend std::ostream& operator<< (std::ostream& out, const Accumulator& accumulator);
private:
	int m_counter{ 0 };
};

std::ostream& operator<< (std::ostream& out, const Accumulator& accumulator)
{
	out << accumulator.m_counter;
	return out;
}

template <typename T>
class Point {
public:
	Point(T aIn, T bIn)
		:a{ aIn }, b{ bIn }
	{
	};

	Point& rotate()
	{
		T temp = a;
		a = b;
		b = -temp;
		return *this;
	}
	Point& rotate(Point<T> rotationCentre)
	{
		// shift rotationCentre to origin
		a -= rotationCentre.a;
		b -= rotationCentre.b;

		T temp = a;
		a = b;
		b = -a;

		// shift back to original origin
		a += rotationCentre.a;
		b += rotationCentre.b;
		return *this;
	}

	T a;
	T b;
};

template <typename T>
class Matrix {
public:
	Matrix(int rows, int cols)
		: m_rows{ rows }, m_cols{ cols }
	{
		m_inner.resize(rows * cols);
	};
	Matrix(std::vector<std::vector<T>>& vec)
		: m_rows{ static_cast<int>(vec.size()) }, m_cols{ static_cast<int>(vec[0].size()) }
	{
		for (auto& row : vec)
		{
			m_inner.insert(m_inner.end(), std::make_move_iterator(row.begin()),
				std::make_move_iterator(row.end()));
			row.erase(row.begin(), row.end());
		}
	}

	T& operator()(int row, int col)
	{
		assert(row >= 0 && row <= m_rows);
		assert(col >= 0 && col <= m_cols);
		return m_inner[row * m_cols + col];
	}
	T& operator()(Point<int> point)
	{
		int row = point.a;
		int col = point.b;
		return m_inner[row * m_cols + col];
	}
	int getRows() { return m_rows; }
	int getCols() { return m_cols; }

private:
	std::vector<T> m_inner;
	int m_rows = 0;
	int m_cols = 0;
};
