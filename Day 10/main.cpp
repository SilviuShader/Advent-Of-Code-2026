#include <iostream>
#include <fstream>

#include <string>
#include <vector>
#include <queue>
#include <set>
#include <functional>

using namespace std;

enum class CellTypes
{
	Robot,
	Obstacle,
	Empty,
	SafeZone
};

struct CellInfo
{
	CellTypes cellType;
};

typedef vector<vector<CellInfo>> Map;
typedef pair<vector<pair<int, int>>, int> BoardcastQueueData;

static int DY[] = { 0, -1, 0, 1 };
static int DX[] = { -1, 0, 1, 0 };

bool ValidPosition(const Map& map, const pair<int, int>& pos)
{
	if (pos.first < 0  || pos.first  >= map.size() ||
		pos.second < 0 || pos.second >= map[0].size())
		return false;

	return true;
}

int SolveRobot(const Map& map, const pair<int, int>& robotPos, pair<int, int>& outputDestination)
{
	set<pair<int, int>> visitedCells;
	queue<pair<pair<int, int>, int>> cellsQueue;
	cellsQueue.emplace(robotPos, 0);
	visitedCells.insert(robotPos);

	while (!cellsQueue.empty())
	{
		auto currentCellInfo = cellsQueue.front();
		cellsQueue.pop();

		for (int dir = 0; dir < 4; dir++)
		{
			const auto nextPos = make_pair(currentCellInfo.first.first + DY[dir], currentCellInfo.first.second + DX[dir]);
			if (!ValidPosition(map, nextPos))
				continue;

			if (map[nextPos.first][nextPos.second].cellType != CellTypes::Empty && 
				map[nextPos.first][nextPos.second].cellType != CellTypes::SafeZone)
				continue;

			if (visitedCells.contains(nextPos))
				continue;

			int nextDistance = currentCellInfo.second + 1;

			cellsQueue.emplace(nextPos, nextDistance);
			visitedCells.insert(nextPos);

			if (map[nextPos.first][nextPos.second].cellType == CellTypes::SafeZone)
			{
				outputDestination = nextPos;
				return nextDistance;
			}
		}
	}

	return 0;
}

int SolveMapBroadcast(const Map& map, const vector<pair<int, int>>& robotsPositions, const vector<pair<int, int>>& destinationsPositions)
{
	auto compare = [&](const BoardcastQueueData& a, const BoardcastQueueData& b)
	{
		//if (a.second != b.second)
		//	return a.second > b.second;

		int manhattanDistanceA = 0, manhattanDistanceB = 0;
		for (int i = 0; i < a.first.size(); i++)
		{
			manhattanDistanceA += abs(a.first[i].first - destinationsPositions[i].first) + abs(a.first[i].second - destinationsPositions[i].second) + a.second;
			manhattanDistanceB += abs(b.first[i].first - destinationsPositions[i].first) + abs(b.first[i].second - destinationsPositions[i].second) + b.second;
		}

		return manhattanDistanceA > manhattanDistanceB;
	};

	set<vector<pair<int, int>>> visitedCells;
	priority_queue<BoardcastQueueData, vector<BoardcastQueueData>, decltype(compare)> robotsCellsQueue(compare);
	robotsCellsQueue.emplace(robotsPositions, 0);
	visitedCells.insert(robotsPositions);

	while (!robotsCellsQueue.empty())
	{
		const auto [currentCellsInfos, currentDistance] = robotsCellsQueue.top();
		robotsCellsQueue.pop();

		for (int dir = 0; dir < 4; dir++)
		{
			vector<pair<int, int>> nextPositions;
			for (auto currentCellInfo : currentCellsInfos)
				nextPositions.emplace_back(currentCellInfo.first + DY[dir], currentCellInfo.second + DX[dir]);

			bool canMove = false;
			for (int nextIndex = 0; nextIndex < nextPositions.size(); nextIndex++)
			{
				if (!ValidPosition(map, nextPositions[nextIndex]))
				{
					nextPositions[nextIndex] = currentCellsInfos[nextIndex];
					continue;
				}

				if (map[nextPositions[nextIndex].first][nextPositions[nextIndex].second].cellType != CellTypes::Robot &&
					map[nextPositions[nextIndex].first][nextPositions[nextIndex].second].cellType != CellTypes::Empty &&
					map[nextPositions[nextIndex].first][nextPositions[nextIndex].second].cellType != CellTypes::SafeZone)
				{
					nextPositions[nextIndex] = currentCellsInfos[nextIndex];
					continue;
				}

				canMove = true;
			}

			if (!canMove)
				continue;

			if (visitedCells.contains(nextPositions))
				continue;

			int nextDistance = currentDistance + 1;

			robotsCellsQueue.emplace(nextPositions, nextDistance);
			visitedCells.insert(nextPositions);

			bool allSafe = true;
			for (const auto& nextPos : nextPositions)
			{
				if (map[nextPos.first][nextPos.second].cellType != CellTypes::SafeZone)
				{
					allSafe = false;
					break;
				}
			}
			if (allSafe)
				return nextDistance;
		}
	}
}

int SolveMap(const Map& map, const vector<pair<int, int>>& robotsPositions, vector<pair<int, int>>& destinationsPositions)
{
	int sum = 0;
	for (auto& robotPos : robotsPositions)
	{
		pair<int, int> destination;
		sum += SolveRobot(map, robotPos, destination);
		destinationsPositions.push_back(destination);
	}

	return sum;
}

int main()
{
	ifstream fin("input.txt");
	string fileLine;

	vector<pair<Map, vector<pair<int, int>>>> maps;
	Map currentMap;
	vector<pair<int, int>> robotsPositions;
	while (getline(fin, fileLine))
	{
		if (fileLine.empty())
		{
			maps.emplace_back(currentMap, robotsPositions);
			currentMap = Map();
			robotsPositions = vector<pair<int, int>>();
			continue;
		}

		vector<CellInfo> currentMapLine;
		for (auto chr : fileLine)
		{
			CellInfo cellInfo;
			switch (chr)
			{
			case '#':
				cellInfo.cellType = CellTypes::Obstacle;
				break;
			case '@':
				cellInfo.cellType = CellTypes::Robot;
				break;
			case '.':
				cellInfo.cellType = CellTypes::Empty;
				break;
			case 'S':
				cellInfo.cellType = CellTypes::SafeZone;
				break;
			}
			currentMapLine.push_back(cellInfo);

			if (cellInfo.cellType == CellTypes::Robot)
				robotsPositions.emplace_back(currentMap.size(), currentMapLine.size() - 1);
		}
		currentMap.push_back(currentMapLine);
	}
	maps.emplace_back(currentMap, robotsPositions);

	fin.close();

	uint64_t result1 = 1;
	vector<vector<pair<int, int>>> mapsDestinations;
	for (const auto& [map, robotsPositions] : maps)
	{
		vector<pair<int, int>> destinationsPositions;
		result1 *= SolveMap(map, robotsPositions, destinationsPositions);
		mapsDestinations.push_back(destinationsPositions);
	}
	cout << result1 << '\n';

	uint64_t result2 = 1;
	int mapIndex = 0;
	for (const auto& [map, robotsPositions] : maps)
	{
		result2 *= SolveMapBroadcast(map, robotsPositions, mapsDestinations[mapIndex]);
		mapIndex++;
	}
	cout << result2 << '\n';

	return 0;
}