#include <fstream>
#include <iostream>

#include <string>
#include <unordered_map>
#include <vector>

#include <ranges>
#include <algorithm>

using namespace std;

int GetDistanceIncrement(const int currentPosition, const char waypointChar)
{
	int rawCharPosition = -1;

	switch (waypointChar)
	{
	case 'r':
		rawCharPosition = 0;
		break;
	case 'o':
		rawCharPosition = 1;
		break;
	case 'y':
		rawCharPosition = 2;
		break;
	case 'g':
		rawCharPosition = 3;
		break;
	case 'b':
		rawCharPosition = 4;
		break;
	case 'v':
		rawCharPosition = 5;
		break;
	}

	if (rawCharPosition == -1)
		return 0;

	if (currentPosition >= rawCharPosition)
		rawCharPosition += 6;

	return rawCharPosition - currentPosition;
}

int Solve1(const string& inputWaypointsStr)
{
	int currentPosition = 0;
	int answer1 = 0;

	for (const auto& waypointChar : inputWaypointsStr)
	{
		// TODO: Copy pasta check
		if (waypointChar != 'r' && waypointChar != 'o' && waypointChar != 'y' &&
			waypointChar != 'g' && waypointChar != 'b' && waypointChar != 'v')
			continue;

		const auto increment = GetDistanceIncrement(currentPosition, waypointChar);

		answer1 += increment;
		currentPosition += increment;
		currentPosition %= 6;
	}

	return answer1;
}

int main()
{
	string inputWaypointsStr;
	ifstream fin("input.txt");
	fin >> inputWaypointsStr;
	fin.close();

	cout << Solve1(inputWaypointsStr) << '\n';

	unordered_map<char, int> remainingCharacters;
	for (const auto& waypointChar : inputWaypointsStr)
	{
		if (waypointChar != 'r' && waypointChar != 'o' && waypointChar != 'y' && 
			waypointChar != 'g' && waypointChar != 'b' && waypointChar != 'v')
			continue;

		if (!remainingCharacters.contains(waypointChar))
			remainingCharacters[waypointChar] = 0;

		remainingCharacters[waypointChar]++;
	}

	int currentPosition = 0;
	int answer2 = 0;
	while (!remainingCharacters.empty())
	{
		vector<pair<char, int>> possibleIncrements;

		for (const auto& waypointChar : remainingCharacters | views::keys)
			possibleIncrements.emplace_back(waypointChar, GetDistanceIncrement(currentPosition, waypointChar));

		ranges::sort(possibleIncrements.begin(), possibleIncrements.end(), [&](const auto& a, const auto& b)
		{
			return a.second > b.second;
		});

		const auto chosenWaypoint = possibleIncrements[0];

		answer2 += chosenWaypoint.second;

		currentPosition += chosenWaypoint.second;
		currentPosition %= 6;

		remainingCharacters[chosenWaypoint.first]--;
		if (remainingCharacters[chosenWaypoint.first] <= 0)
			remainingCharacters.erase(chosenWaypoint.first);
	}

	cout << answer2 << '\n';
	
	return 0;
}