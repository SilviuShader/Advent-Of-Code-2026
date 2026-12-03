#include <iostream>
#include <fstream>

#include <vector>

using namespace std;

struct Vector2Int
{
	int y;
	int x;

	explicit Vector2Int(int = 0, int = 0);

	              Vector2Int operator+(const Vector2Int&) const;
	[[nodiscard]] bool       InsideMatrix(int, int) const;
};


Vector2Int::Vector2Int(const int y, const int x) :
	y(y),
	x(x)
{
}

Vector2Int Vector2Int::operator+(const Vector2Int& other) const
{
	return Vector2Int {y + other.y, x + other.x};
}

bool Vector2Int::InsideMatrix(const int rows, const int columns) const
{
	if (y < 0 || y >= rows || x < 0 || x >= columns)
		return false;

	return true;
}

constexpr static char TREE_CHARACTER = '#';

namespace
{
	char SampleMap(
		const vector<vector<char>>& map, 
		const Vector2Int&           position)
	{
		return map[position.y][position.x];
	}
}

int main()
{
	string line;
	vector<vector<char>> map;
	ifstream fin("input.txt");
	while (fin >> line)
	{
		vector<char> mapLine;
		for (const auto& chr : line)
			mapLine.push_back(chr);
		map.push_back(mapLine);
	}
	fin.close();

	auto squares = 0;
	auto rotatedSquares = 0;
	
	const auto rowSize = static_cast<int>(map.size());
	for (int y = 0; y < rowSize; y++)
	{
		const auto lineSize = static_cast<int>(map[y].size());
		for (auto x = 0; x < lineSize; x++)
		{
			const auto origin = Vector2Int(y, x);

			if (SampleMap(map, origin) != TREE_CHARACTER)
				continue;

			const auto maxOffset = max(rowSize, lineSize) - min(origin.y, origin.x);
			for (auto offset = 1; offset < maxOffset; offset++)
			{
				for (auto angle = 0; angle < offset; angle++)
				{
					const auto dU = Vector2Int(-angle, offset - angle);
					const auto dV = Vector2Int(offset - angle, angle);
					
					const auto uCorner = origin + dU;
					const auto vCorner = origin + dV;
					const auto diagonalCorner = origin + dU + dV;

					if (!uCorner       .InsideMatrix(rowSize, lineSize) ||
						!vCorner       .InsideMatrix(rowSize, lineSize) ||
						!diagonalCorner.InsideMatrix(rowSize, lineSize))
						continue;

					if (SampleMap(map, uCorner) != TREE_CHARACTER)
						continue;

					if (SampleMap(map, vCorner) != TREE_CHARACTER)
						continue;

					if (SampleMap(map, diagonalCorner) != TREE_CHARACTER)
						continue;

					if (angle == 0)
						squares++;

					rotatedSquares++;
				}
			}
		}
	}

	cout << squares        << '\n';
	cout << rotatedSquares << '\n';

	return 0;
}
