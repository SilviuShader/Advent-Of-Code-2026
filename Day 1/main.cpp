#include <fstream>
#include <iostream>

#include <unordered_map>
#include <algorithm>

using namespace std;

namespace
{
	struct ObjectInfo
	{
		int id;
		int frequency;

		explicit ObjectInfo(
			int = 0, 
			int = 0);
	};

	ObjectInfo::ObjectInfo(
		const int i, 
		const int f) :
		id(i),
		frequency(f)
	{
	}

	void ReadInput(unordered_map<int, int>& objectsFrequencies)
	{
		ifstream fin("input.txt");

		int currentId;
		while (fin >> currentId)
		{
			if (!objectsFrequencies.contains(currentId))
				objectsFrequencies[currentId] = 0;
			objectsFrequencies[currentId]++;
		}

		fin.close();
	}

	void GetObjectsSorted(
		const unordered_map<int, int>& idsFrequencies, 
		      vector<ObjectInfo>&      sortedObjects)
	{
		sortedObjects.reserve(idsFrequencies.size());
		for (const auto& [id, frequency] : idsFrequencies)
			sortedObjects.emplace_back(id, frequency);

		ranges::sort(sortedObjects, [&](
			const ObjectInfo& a, 
			const ObjectInfo& b)
		{
			return a.frequency < b.frequency;
		});
	}

	int ComputeIdsProduct(
		const vector<ObjectInfo>& sortedObjects, 
		const size_t              i1, 
		const size_t              i2, 
		const size_t              i3)
	{
		return sortedObjects[i1].id * sortedObjects[i2].id * sortedObjects[i3].id;
	}
}

int main()
{
	unordered_map<int, int> objectsFrequencies;
	vector<ObjectInfo> sortedObjects;

	ReadInput(objectsFrequencies);
	GetObjectsSorted(objectsFrequencies, sortedObjects);

	if (sortedObjects.size() < 3)
		return -1;

	cout <<
		ComputeIdsProduct(
			sortedObjects, 
			sortedObjects.size() - 1, 
			sortedObjects.size() - 2, 
			sortedObjects.size() - 3) << 
		'\n';

	cout << 
		ComputeIdsProduct(
			sortedObjects,
			0,
			1,
			2) <<
		'\n';

	return 0;
}