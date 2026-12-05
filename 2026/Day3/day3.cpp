#include <iostream>
#include <vector>
#include <cassert>
#include "../utils/utils.h"

bool isSquare(Matrix<char>& matrix, int i, int j, int x)
{
	return (matrix(i, j) == '#') &&
		   (matrix(i + x, j) == '#') &&
		   (matrix(i, j + x) == '#') &&
		   (matrix(i + x, j + x) == '#');
}

void countSquares(Matrix<char> matrix, Accumulator& acc)
{
	int rows = matrix.getRows();
	int cols = matrix.getCols();
	for (int i = 0; i < rows - 1; i++)
	{
		for (int j = 0; j < cols - 1; j++)
		{
			int offset = 1;
			while ((i + offset < rows) && (j + offset < cols))
			{
				if (isSquare(matrix, i, j, offset))
				{
					acc(1);
				}
				offset++;
			}
		}
	}
}

bool isRotatedSquare(Matrix<char>& matrix, Point<int>& point, int x)
{
	Point<int> rotationCentre{ 2,2 };
	bool first = (matrix(point) == '#');
	bool second = (matrix(point.rotate(rotationCentre)) == '#');
	bool third = (matrix(point.rotate(rotationCentre)) == '#');
	bool fourth = (matrix(point.rotate(rotationCentre)) == '#');
	return false;
}

// This might be the ugliest thing I've ever written, but it works...
void countSquaresRotated(Matrix<char> matrix, Accumulator& acc)
{
	int rows = matrix.getRows();
	int cols = matrix.getCols();
	for (int i = 0; i < rows - 1; i++)
	{
		for (int j = 0; j < cols - 1; j++)
		{
			for (int size = 2; (size <= rows - i) && (size <= cols - j); size++)
			{
				for (int offset = 0; offset < size - 1; offset++)
				{
					bool first = (matrix(i, j + offset) == '#');
					bool second = (matrix(i + offset, j + (size - 1)) == '#');
					bool third = (matrix(i + (size - 1), j + (size - 1) - offset) == '#');
					bool fourth = (matrix(i + (size - 1) - offset, j) == '#');
					if (first && second && third && fourth)
						acc(1);
				}
			}
		}
	}
}

int main()
{
	std::string input{ loadData("2026/Day3/input.txt") };
	std::vector<std::string> inputSplit{ split(input) };
	std::vector<std::vector<char>> inputAsSymbols;
	for (auto& string : inputSplit)
	{
		inputAsSymbols.insert(inputAsSymbols.end(), std::vector<char>(string.begin(), string.end()));
	}
	Matrix<char> forest{ inputAsSymbols };
	Accumulator acc{};
	countSquares(forest, acc);
	std::cout << "Number of squares: " << acc << std::endl;

	acc.reset();
	countSquaresRotated(forest, acc);

	std::cout << "Number of rotated squares: " << acc << std::endl;
	return 0;
}