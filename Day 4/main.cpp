#include <iostream>
#include <fstream>

#include <string>
#include <utility>
#include <vector>

using namespace std;

const     string AVAILABLE_COLORS = "roygbv";
constexpr char   UNKNOWN_COLOR    = '?';

namespace
{
	string CONCAT_STRING;

	bool Backtr(
		const string& barcode,
		const int     instructionsLimit,
		const int     characterIndex)
	{
		if (characterIndex == instructionsLimit)
		{
			for (int startingPos = instructionsLimit; cmp_less(startingPos, barcode.size()); startingPos += instructionsLimit)
			{
				for (int i = 0; i < instructionsLimit; i++)
				{
					if (startingPos + i >= static_cast<int>(barcode.size()))
						break;

					if (barcode[startingPos + i] != CONCAT_STRING[i] && barcode[startingPos + i] != UNKNOWN_COLOR)
						return false;
				}
			}

			return true;
		}
		else
		{
			if (barcode[characterIndex] != UNKNOWN_COLOR)
			{
				CONCAT_STRING += barcode[characterIndex];
				const auto result = Backtr(barcode, instructionsLimit, characterIndex + 1);
				CONCAT_STRING.pop_back();
				return result;
			}
			for (const auto possibleColor : AVAILABLE_COLORS)
			{
				bool canProceed = true;
				for (auto nextPosition = characterIndex + instructionsLimit; cmp_less(nextPosition, barcode.size()); nextPosition += instructionsLimit)
				{
					if (barcode[nextPosition] != possibleColor && barcode[nextPosition] != UNKNOWN_COLOR)
					{
						canProceed = false;
						break;
					}
				}

				if (canProceed)
				{
					CONCAT_STRING += possibleColor;
					const auto result = Backtr(barcode, instructionsLimit, characterIndex + 1);
					CONCAT_STRING.pop_back();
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

	string fullBarcode;
	for (const auto& barcode : inputBarcodes)
		fullBarcode += barcode;

	cout << GetBarcodeInstructionsCount(fullBarcode) << '\n';

	return 0;
}