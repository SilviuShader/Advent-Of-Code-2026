#include <iostream>
#include <fstream>

#include <string>
#include <vector>

using namespace std;

const     string AVAILABLE_COLORS = "roygbv";
constexpr char   UNKNOWN_COLOR    = '?';

string concatString = "";

bool Backtr(
	const string& barcode, 
	const int     instructionsLimit, 
	const int     characterIndex)
{
	if (characterIndex == instructionsLimit)
	{
		// TODO: Check if valid
		for (int startingPos = instructionsLimit; startingPos < barcode.size(); startingPos += instructionsLimit)
		{
			for (int i = 0; i < instructionsLimit; i++)
			{
				if (startingPos + i >= barcode.size())
					break;

				if (barcode[startingPos + i] != concatString[i] && barcode[startingPos + i] != UNKNOWN_COLOR)
					return false;
			}
		}

		return true;
	}
	else
	{
		if (barcode[characterIndex] != UNKNOWN_COLOR)
		{
			concatString += barcode[characterIndex];
			auto result = Backtr(barcode, instructionsLimit, characterIndex + 1);
			concatString.pop_back();
			return result;
		}
		for (const auto possibleColor : AVAILABLE_COLORS)
		{
			bool canProceed = true;
			for (int nextPosition = characterIndex + instructionsLimit; nextPosition < barcode.size(); nextPosition += instructionsLimit)
			{
				if (barcode[nextPosition] != possibleColor && barcode[nextPosition] != UNKNOWN_COLOR)
				{
					canProceed = false;
					break;
				}
			}

			if (canProceed)
			{
				concatString += possibleColor;
				auto result = Backtr(barcode, instructionsLimit, characterIndex + 1);
				concatString.pop_back();
				if (result)
					return true;
			}
		}

		return false;
	}
}

bool HasSolution(const string& barcode, const int instructionsLimit)
{
	return Backtr(barcode, instructionsLimit, 0);
}

int GetBarcodeInstructionsCount(const string& inputBarcode)
{
	int instructionsRequired = 1;

	while (!HasSolution(inputBarcode, instructionsRequired))
		instructionsRequired++;

	return instructionsRequired;
}

int main()
{
	vector<string> inputBarcodes;
	ifstream fin("input.txt");
	string currentBarCode;
	while (fin >> currentBarCode)
		inputBarcodes.push_back(currentBarCode);
	fin.close();

	int answer1 = 0;
	for (const auto& barcode : inputBarcodes)
		answer1 += GetBarcodeInstructionsCount(barcode);

	cout << answer1 << '\n';

	string fullBarCode = "";
	for (const auto& barcode : inputBarcodes)
		fullBarCode += barcode;

	cout << GetBarcodeInstructionsCount(fullBarCode) << '\n';

	return 0;
}