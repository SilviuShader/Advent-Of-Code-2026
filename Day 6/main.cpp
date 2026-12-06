#include <iostream>
#include <fstream>
#include <sstream>

#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <queue>

using namespace std;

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

	for (int i = 1; i < matrix.size(); i++)
	{
		for (int j = 1; j < matrix[i].size(); j++)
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

pair<int, int> TransformCoordinates(const vector<vector<int>>& matrix, const pair<int, int>& coords, bool flipRow, bool flipColumn, bool swapRowColumn)
{
	pair<int, int> res = coords;
	if (flipRow)
		res.first = matrix.size() - 1 - res.first;
	if (flipColumn)
		res.second = matrix[0].size() - 1 - res.second;

	if (swapRowColumn)
		res = make_pair(res.second, res.first);

	return res;
}

pair<int, int> FindInMatrix(const vector<vector<int>>& matrix, int targetId)
{
	pair<int, int> targetCoordsId1 = make_pair(47, 30);
	pair<int, int> targetCoordsId2 = make_pair(29, 59);
	pair<int, int> targetCoordsId3 = make_pair(56, 35);

	pair<int, int> targetDelta21 = make_pair(targetCoordsId2.first - targetCoordsId1.first, targetCoordsId2.second - targetCoordsId1.second);
	pair<int, int> targetDelta31 = make_pair(targetCoordsId3.first - targetCoordsId1.first, targetCoordsId3.second - targetCoordsId1.second);

	pair<int, int> foundCoordsId1;
	pair<int, int> foundCoordsId2;
	pair<int, int> foundCoordsId3;
	pair<int, int> foundCoordsTarget;

	for (int i = 0; i < matrix.size(); i++)
	{
		for (int j = 0; j < matrix[i].size(); j++)
		{
			int currentId = matrix[i][j];
			if (currentId == 1)
				foundCoordsId1 = make_pair(i, j);
			if (currentId == 2)
				foundCoordsId2 = make_pair(i, j);
			if (currentId == 3)
				foundCoordsId3 = make_pair(i, j);
			if (currentId == targetId)
				foundCoordsTarget = make_pair(i, j);
		}
	}

	pair<int, int> foundDelta21     = make_pair(foundCoordsId2.first    - foundCoordsId1.first, foundCoordsId2.second - foundCoordsId1.second);
	pair<int, int> foundDelta31     = make_pair(foundCoordsId3.first    - foundCoordsId1.first, foundCoordsId3.second - foundCoordsId1.second);
	pair<int, int> foundDeltaTarget = make_pair(foundCoordsTarget.first - foundCoordsId1.first, foundCoordsTarget.second - foundCoordsId1.second);

	if (abs(foundDelta21.first) != abs(targetDelta21.first))
	{
		foundDelta21     = make_pair(foundDelta21.second, foundDelta21.first);
		foundDelta31     = make_pair(foundDelta31.second, foundDelta31.first);
		foundDeltaTarget = make_pair(foundDeltaTarget.second, foundDeltaTarget.first);
	}
	if (foundDelta21.first != targetDelta21.first)
	{
		foundDelta21.first     = -foundDelta21.first;
		foundDelta31.first     = -foundDelta31.first;
		foundDeltaTarget.first = -foundDeltaTarget.first;
	}
	if (foundDelta21.second != targetDelta21.second)
	{
		foundDelta21.second      = -foundDelta21.second;
		foundDelta31.second      = -foundDelta31.second;
		foundDeltaTarget.second = -foundDeltaTarget.second;
	}

	return make_pair(targetCoordsId1.first + foundDeltaTarget.first, targetCoordsId1.second + foundDeltaTarget.second);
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

	pair<int, int> coords = FindInMatrix(matrix, 2026);
	cout << coords.first << "," << coords.second << '\n';

	return 0;
}