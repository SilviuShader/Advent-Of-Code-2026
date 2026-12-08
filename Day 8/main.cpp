#include <iostream>
#include <fstream>

#include <string>
#include <algorithm>
#include <vector>

using namespace std;

struct AppendedRange
{
	pair<uint64_t, uint64_t> currentRange;
	pair<uint64_t, uint64_t> tookFromRange;
};

string Solve1(const string& seed, const int passwordStart, const int passwordLength)
{
	string currentSeed = seed;

	int step = 1;
	while (currentSeed.length() < passwordStart + passwordLength)
	{
		string substr = currentSeed.substr(step - 1, step);
		ranges::reverse(substr);
		currentSeed.append(substr);
		step++;
	}

	return currentSeed.substr(passwordStart - 1, passwordLength);
}

int main()
{
	ifstream fin("input.txt");
	string seedWord, seed;
	string passwordWord, passwordStartWord, passwordLengthWord;
	uint64_t passwordStart, passwordLength;

	fin >> seedWord >> seed >> passwordWord >> passwordStartWord >> passwordStart >> passwordWord >> passwordLengthWord >> passwordLength;

	fin.close();

	cout << Solve1(seed, passwordStart, passwordLength) << '\n';

	uint64_t offset = 100000000000000;
	uint64_t minimumLength = passwordStart + passwordLength + offset;

	vector<AppendedRange> appendedRanges;

	int step = 1;
	uint64_t currentSeedLength = seed.length();
	while (currentSeedLength < minimumLength)
	{
		AppendedRange appendedRange;
		appendedRange.currentRange = make_pair(currentSeedLength, step);
		appendedRange.tookFromRange = make_pair(step - 1, step);

		currentSeedLength += step;
		step++;

		appendedRanges.push_back(appendedRange);
	}

	string password2 = "";

	//int iters = 0;
	for (uint64_t finalPosition = offset + passwordStart - 1; finalPosition < offset + passwordStart - 1 + passwordLength; finalPosition++)
	{
		auto currentReferencePosition = finalPosition;

		while (currentReferencePosition >= seed.length())
		{
			int rangeIndex = appendedRanges.size() - 1;
			AppendedRange currentRange = appendedRanges[rangeIndex];
			while (currentReferencePosition < currentRange.currentRange.first)
			{
				rangeIndex--;
				currentRange = appendedRanges[rangeIndex];
			}

			uint64_t offsetInCurrentRange = currentReferencePosition - currentRange.currentRange.first;
			currentReferencePosition = currentRange.tookFromRange.first + currentRange.tookFromRange.second - 1 - offsetInCurrentRange;
		}

		password2 += seed[currentReferencePosition];
	}

	cout << password2 << '\n';


	return 0;
}