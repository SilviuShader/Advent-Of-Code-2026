#include <iostream>
#include <fstream>
#include <sstream>

#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <queue>

using namespace std;

constexpr static int ID_TO_FIND = 2026;

namespace
{
	struct Vector2Int
	{
		int y;
		int x;

		explicit Vector2Int(int = 0, int = 0);

		Vector2Int operator+(const Vector2Int&) const;
		Vector2Int operator-(const Vector2Int&) const;

	};


	Vector2Int::Vector2Int(const int y, const int x) :
		y(y),
		x(x)
	{}

	Vector2Int Vector2Int::operator+(const Vector2Int& other) const
	{
		return Vector2Int{ y + other.y, x + other.x };
	}

	Vector2Int Vector2Int::operator-(const Vector2Int& other) const
	{
		return Vector2Int{ y - other.y, x - other.x };
	}

	void PushLinkToGraph(
		const int                              a,
		const int                              b,
		unordered_map<int, unordered_set<int>>& graph)
	{
		if (!graph.contains(a))
			graph[a] = unordered_set<int>();

		if (!graph.contains(b))
			graph[b] = unordered_set<int>();

		graph[a].insert(b);
		graph[b].insert(a);
	}

	int PickNextSideNeighbor(int currentNode, const unordered_map<int, unordered_set<int>>& rawGraph, const unordered_set<int>& usedNodes)
	{
		int chosenNeighbor = -1;
		for (auto neighbor : rawGraph.at(currentNode))
		{
			if (usedNodes.contains(neighbor))
				continue;

			if (rawGraph.at(neighbor).size() <= 3)
			{
				chosenNeighbor = neighbor;
				break;
			}
		}

		return chosenNeighbor;
	}

	void BuildMatrix(
		const unordered_map<int, unordered_set<int>>& rawGraph,
		      vector<vector<int>>&                    matrix)
	{
		int cornerNode = -1;
		for (auto& [node, neighbors] : rawGraph)
		{
			if (neighbors.size() == 2)
			{
				cornerNode = node;
				break;
			}
		}

		vector<int> firstLine;
		unordered_set<int> usedNodes;

		firstLine.push_back(cornerNode);
		usedNodes.insert(cornerNode);

		int currentNode = cornerNode;
		bool foundOtherCorner = false;
		while (!foundOtherCorner)
		{
			int chosenNeighbor = PickNextSideNeighbor(currentNode, rawGraph, usedNodes);

			firstLine.push_back(chosenNeighbor);
			usedNodes.insert(chosenNeighbor);

			if (rawGraph.at(chosenNeighbor).size() == 2)
				foundOtherCorner = true;

			currentNode = chosenNeighbor;
		}
		matrix.push_back(firstLine);

		currentNode = cornerNode;
		foundOtherCorner = false;
		while (!foundOtherCorner)
		{
			int chosenNeighbor = PickNextSideNeighbor(currentNode, rawGraph, usedNodes);

			vector newLine(firstLine.size(), -1);
			newLine[0] = chosenNeighbor;
			matrix.push_back(newLine);
			usedNodes.insert(chosenNeighbor);

			if (rawGraph.at(chosenNeighbor).size() == 2)
				foundOtherCorner = true;

			currentNode = chosenNeighbor;
		}

		for (int i = 1; cmp_less(i, matrix.size()); i++)
		{
			for (int j = 1; cmp_less(j, matrix[i].size()); j++)
			{
				const auto& prevRowNeighbors = rawGraph.at(matrix[i - 1][j]);
				const auto& prevColNeighbors = rawGraph.at(matrix[i][j - 1]);

				for (auto& prevRowNeighbor : prevRowNeighbors)
				{
					if (usedNodes.contains(prevRowNeighbor))
						continue;

					if (prevColNeighbors.contains(prevRowNeighbor))
					{
						matrix[i][j] = prevRowNeighbor;
						usedNodes.insert(prevRowNeighbor);
						break;
					}
				}
			}
		}
	}

	Vector2Int FindInMatrix(
		const vector<vector<int>>& matrix, 
		const int                  targetId)
	{
		auto targetCoordsId1 = Vector2Int(47, 30);
		auto targetCoordsId2 = Vector2Int(29, 59);
		auto targetCoordsId3 = Vector2Int(56, 35);

		auto targetDelta21 = targetCoordsId2 - targetCoordsId1;
		auto targetDelta31 = targetCoordsId3 - targetCoordsId1;

		Vector2Int foundCoordsId1;
		Vector2Int foundCoordsId2;
		Vector2Int foundCoordsId3;
		Vector2Int foundCoordsTarget;

		for (int i = 0; cmp_less(i, matrix.size()); i++)
		{
			for (int j = 0; cmp_less(j, matrix[i].size()); j++)
			{
				const auto coordsVector = Vector2Int(i, j);

				auto currentId = matrix[i][j];
				if (currentId == 1)
					foundCoordsId1 = coordsVector;
				if (currentId == 2)
					foundCoordsId2 = coordsVector;
				if (currentId == 3)
					foundCoordsId3 = coordsVector;
				if (currentId == targetId)
					foundCoordsTarget = coordsVector;
			}
		}

		auto foundDelta21 = foundCoordsId2 - foundCoordsId1;
		auto foundDelta31 = foundCoordsId3 - foundCoordsId1;
		auto foundDeltaTarget = foundCoordsTarget - foundCoordsId1;

		if (abs(foundDelta21.y) != abs(targetDelta21.y) || abs(foundDelta31.y) != abs(targetDelta31.y))
		{
			foundDelta21 = Vector2Int(foundDelta21.x, foundDelta21.y);
			foundDelta31 = Vector2Int(foundDelta31.x, foundDelta31.y);
			foundDeltaTarget = Vector2Int(foundDeltaTarget.x, foundDeltaTarget.y);
		}

		if (foundDelta21.y != targetDelta21.y || foundDelta31.y != targetDelta31.y)
		{
			foundDelta21.y = -foundDelta21.y;
			foundDelta31.y = -foundDelta31.y;
			foundDeltaTarget.y = -foundDeltaTarget.y;
		}
		if (foundDelta21.x != targetDelta21.x || foundDelta31.x != targetDelta31.x)
		{
			foundDelta21.x = -foundDelta21.x;
			foundDelta31.x = -foundDelta31.x;
			foundDeltaTarget.x = -foundDeltaTarget.x;
		}

		return targetCoordsId1 + foundDeltaTarget;
	}
}

int main()
{
	unordered_map<int, unordered_set<int>> rawGraph;

	ifstream fin("input.txt");
	string inputLine;
	while (fin >> inputLine)
	{
		stringstream ss;
		ss << inputLine;
		int firstNode;
		char separator;
		ss >> firstNode >> separator;
		int nextNode;
		while (ss >> nextNode)
		{
			ss >> separator;
			PushLinkToGraph(firstNode, nextNode, rawGraph);
			PushLinkToGraph(nextNode, firstNode, rawGraph);
		}
	}
	fin.close();

	vector<vector<int>> matrix;
	BuildMatrix(rawGraph, matrix);

	int answer1 = matrix[matrix.size() / 2][matrix[0].size() / 2];
	cout << answer1 << '\n';

	auto coords = FindInMatrix(matrix, ID_TO_FIND);
	cout << coords.y << "," << coords.x << '\n';

	return 0;
}