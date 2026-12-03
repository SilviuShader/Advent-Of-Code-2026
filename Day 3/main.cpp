#include <iostream>
#include <fstream>

#include <vector>

using namespace std;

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

	int squares = 0;
	int rotatedSquares = 0;
	for (int row = 0; row < map.size(); row++)
	{
		int lineSize = map[row].size();
		for (int col = 0; col < lineSize; col++)
		{
			if (map[row][col] != '#')
				continue;

			for (int offset = 1; offset < (map.size() + lineSize); offset++) // TODO: Optimize this for
			{
				for (int angle = 0; angle < offset; angle++)
				{
					pair<int, int> dU = make_pair(-angle, offset - angle);
					pair<int, int> dV = make_pair(offset - angle, angle);
					pair<int, int> diagonal = make_pair(dU.first + dV.first, dU.second + dV.second);

					if (row + dU.first >= map.size() || row + dV.first >= map.size() || row + diagonal.first >= map.size() ||
						row + dU.first < 0          || row + dV.first < 0          || row + diagonal.first < 0)
						continue;

					if (col + dU.second >= lineSize || col + dV.second >= lineSize || col + diagonal.second >= lineSize ||
						col + dU.second < 0          || col + dV.second < 0          || col + diagonal.second < 0)
						continue;

					if (map[row + dU.first][col + dU.second] != '#')
						continue;

					if (map[row + dV.first][col + dV.second] != '#')
						continue;

					if (map[row + diagonal.first][col + diagonal.second] != '#')
						continue;

					if (angle == 0)
						squares++;

					rotatedSquares++;
				}
			}
		}
	}

	cout << squares << '\n';
	cout << rotatedSquares << '\n';

	return 0;
}