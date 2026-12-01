#include <fstream>
#include <iostream>

#include <unordered_map>
#include <algorithm>

using namespace std;

int main()
{
	ifstream fin("input.txt");
	unordered_map<int, int> idsFrequencies;

	int currentId;
	while (fin >> currentId)
	{
		if (!idsFrequencies.contains(currentId))
			idsFrequencies[currentId] = 0;
		idsFrequencies[currentId]++;
	}

	fin.close();

	vector<pair<int, int>> sortedIds;

	sortedIds.reserve(idsFrequencies.size());
	for (const auto& [id, frequency] : idsFrequencies)
		sortedIds.emplace_back(id, frequency);

	ranges::sort(sortedIds, [&](const auto& a, const auto& b)
	{
		return a.second < b.second;
	});

	if (sortedIds.size() < 3)
		return -1;

	cout << 
		sortedIds[sortedIds.size() - 1].first * 
		sortedIds[sortedIds.size() - 2].first * 
		sortedIds[sortedIds.size() - 3].first << 
		'\n';

	cout << 
		sortedIds[0].first * 
		sortedIds[1].first * 
		sortedIds[2].first << 
		'\n';

	return 0;
}