#include <fstream>
#include <iostream>

#include <string>
#include <unordered_map>
#include <vector>

#include <ranges>
#include <algorithm>

using namespace std;

namespace
{
	struct WaypointFrequency
	{
		           int  frequency;
		           char character;
		[[unused]] char padding1, padding2, padding3;

		explicit WaypointFrequency(int = 0, char = 'r');
	};

	WaypointFrequency::WaypointFrequency(const int f, const char c) :
		frequency(f),
		character(c), 
		padding1(0), padding2(0), padding3(0)
	{
	}

	unordered_map<char, int> RAW_WAYPOINTS_POSITIONS = 
	{
		{'r', 0},
		{'o', 1},
		{'y', 2},
		{'g', 3},
		{'b', 4},
		{'v', 5}
	};

	bool ValidWaypointCharacter(const char waypointChar)
	{
		if (waypointChar != 'r' && waypointChar != 'o' && waypointChar != 'y' &&
			waypointChar != 'g' && waypointChar != 'b' && waypointChar != 'v')
			return false;

		return true;
	}

	int GetDistanceIncrement(
		const int  currentPosition, 
		const char waypointChar)
	{
		if (!RAW_WAYPOINTS_POSITIONS.contains(waypointChar))
			return 0;
		
		auto rawCharPosition = RAW_WAYPOINTS_POSITIONS[waypointChar];

		if (currentPosition >= rawCharPosition)
			rawCharPosition += 6;

		return rawCharPosition - currentPosition;
	}

	int Solve1(const string& inputWaypointsStr)
	{
		auto currentPosition = 0;
		auto answer1 = 0;

		for (const auto& waypointChar : inputWaypointsStr)
		{
			if (!ValidWaypointCharacter(waypointChar))
				continue;

			const auto increment = GetDistanceIncrement(currentPosition, waypointChar);

			currentPosition += increment;
			currentPosition %= 6;

			answer1 += increment;
		}

		return answer1;
	}

	int Solve2(const string& inputWaypointsStr)
	{
		unordered_map<char, int> remainingCharacters;
		for (const auto& waypointChar : inputWaypointsStr)
		{
			if (!ValidWaypointCharacter(waypointChar))
				continue;

			if (!remainingCharacters.contains(waypointChar))
				remainingCharacters[waypointChar] = 0;

			remainingCharacters[waypointChar]++;
		}

		auto currentPosition = 0;
		auto answer2         = 0;
		while (!remainingCharacters.empty())
		{
			vector<WaypointFrequency> possibleIncrements;

			for (const auto& waypointChar : remainingCharacters | views::keys)
				possibleIncrements.emplace_back(GetDistanceIncrement(currentPosition, waypointChar), waypointChar);

			ranges::sort(
				possibleIncrements.begin(), 
				possibleIncrements.end(), [&](
					const WaypointFrequency& a, 
					const WaypointFrequency& b)
			{
				return a.frequency > b.frequency;
			});

			const auto chosenWaypoint = possibleIncrements[0];

			currentPosition += chosenWaypoint.frequency;
			currentPosition %= 6;

			remainingCharacters[chosenWaypoint.character]--;
			if (remainingCharacters[chosenWaypoint.character] <= 0)
				remainingCharacters.erase(chosenWaypoint.character);

			answer2 += chosenWaypoint.frequency;
		}

		return answer2;
	}
}

int main()
{
	string inputWaypointsStr;
	ifstream fin("input.txt");
	fin >> inputWaypointsStr;
	fin.close();

	cout << Solve1(inputWaypointsStr) << '\n';
	cout << Solve2(inputWaypointsStr) << '\n';
	
	return 0;
}