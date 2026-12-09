#include <iostream>
#include <fstream>
#include <ranges>
#include <sstream>
#include <queue>
#include <algorithm>

#include <string>
#include <unordered_map>
#include <unordered_set>

using namespace std;

struct Vector2Int
{
	int y;
	int x;

	explicit Vector2Int(int = 0, int = 0);

	Vector2Int operator+(const Vector2Int&) const;
	Vector2Int operator-(const Vector2Int&) const;

	pair<int, int> ToPair();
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

pair<int, int> Vector2Int::ToPair()
{
	return make_pair(y, x);
}

enum class SymbolInfoTypes
{
	FixedPosition,
	Offset,
	Between
};

struct BetweenSymbolsData
{
	string symbolA;
	string symbolB;

	BetweenSymbolsData(string a = "", string b = "");
};

struct OffsetSymbolData
{
	Vector2Int offset;
	string     fromSymbol;

	OffsetSymbolData(const Vector2Int& = Vector2Int{ 0, 0 }, string = "");
};

struct SymbolSpecificData
{
	Vector2Int           fixedPosition;
	BetweenSymbolsData   betweenSymbols;
	OffsetSymbolData     offsetFrom;

	SymbolSpecificData();
};

struct SymbolData
{
	vector<pair<SymbolInfoTypes, SymbolSpecificData>> specificData;

	bool                                              precomputedPosition;
	Vector2Int                                        computedPosition;

	SymbolData();
};

BetweenSymbolsData::BetweenSymbolsData(string a, string b) : 
	symbolA(move(a)),
	symbolB(move(b))
{
}

OffsetSymbolData::OffsetSymbolData(const Vector2Int& o, string s) :
	offset(o),
	fromSymbol(std::move(s))
{
}

SymbolSpecificData::SymbolSpecificData() :
	fixedPosition(Vector2Int{ 0, 0 }),
	betweenSymbols(BetweenSymbolsData()),
	offsetFrom(OffsetSymbolData())
{
}

SymbolData::SymbolData() :
	specificData(vector<pair<SymbolInfoTypes, SymbolSpecificData>>()),
	precomputedPosition(false),
	computedPosition(Vector2Int{0, 0})
{
	
}

bool GetPosition(
	const unordered_map<string, unordered_set<string>>&,
	unordered_set<string>&,
	unordered_map<string, SymbolData>&,
	const string& ,
	Vector2Int&,
	bool);

bool TryComputeIndirectly(
	const unordered_map<string, unordered_set<string>>& referencedBy,
	unordered_set<string>& inUse,
	unordered_map<string, SymbolData>& symbolsData,
	const string& symbol,
	Vector2Int& outPosition,
	bool cheat)
{
	if (!referencedBy.contains(symbol))
		return false;

	inUse.insert(symbol);

	bool foundPosition = false;
	Vector2Int currentSymbolPosition = Vector2Int{ 0 ,0 };

	for (const auto& referencingSymbol : referencedBy.at(symbol))
	{
		if (!symbolsData.contains(referencingSymbol))
			continue;

		if (inUse.contains(referencingSymbol))
			continue;

		Vector2Int referencingSymbolPosition;
		if (!GetPosition(referencedBy, inUse, symbolsData, referencingSymbol, referencingSymbolPosition, cheat))
			continue;

		for (auto& [infoType, specificData] : symbolsData[referencingSymbol].specificData)
		{
			switch (infoType)
			{
			case SymbolInfoTypes::Offset:
				if (specificData.offsetFrom.fromSymbol == symbol)
				{
					currentSymbolPosition = referencingSymbolPosition - specificData.offsetFrom.offset;
					foundPosition = true;
				}
				break;
			case SymbolInfoTypes::Between:
			{
				if (specificData.betweenSymbols.symbolA == symbol || specificData.betweenSymbols.symbolB == symbol)
				{
					string otherBetween = specificData.betweenSymbols.symbolB;
					if (otherBetween == symbol)
						otherBetween = specificData.betweenSymbols.symbolA;

					if (!inUse.contains(otherBetween))
					{
						Vector2Int otherBetweenPosition;
						if (GetPosition(referencedBy, inUse, symbolsData, otherBetween, otherBetweenPosition, cheat))
						{
							Vector2Int delta = referencingSymbolPosition - otherBetweenPosition;
							currentSymbolPosition = referencingSymbolPosition + delta;
							foundPosition = true;
						}
					}
				}
			}
			break;
			}
		}

		if (foundPosition)
			break;
	}

	inUse.erase(symbol);

	if (foundPosition)
	{
		SymbolData newData;
		SymbolSpecificData specific;
		specific.fixedPosition = currentSymbolPosition;
		newData.specificData.emplace_back(SymbolInfoTypes::FixedPosition, specific);
		symbolsData[symbol] = newData;

		outPosition = currentSymbolPosition;
		return true;
	}

	return false;
}

bool GetPosition(
	const unordered_map<string, unordered_set<string>>& referencedBy, 
	      unordered_set<string>&                        inUse, 
	      unordered_map<string, SymbolData>&            symbolsData, 
	const string&                                       symbol,
	      Vector2Int&                                   outPosition,
	bool cheat)
{
	if (!symbolsData.contains(symbol))
		return TryComputeIndirectly(referencedBy, inUse, symbolsData, symbol, outPosition, cheat);

	if (symbolsData[symbol].precomputedPosition)
	{
		outPosition = symbolsData[symbol].computedPosition;
		return true;
	}

	const auto& currentSpecificData = symbolsData[symbol].specificData;
	for (auto& [infoType, specificData] : currentSpecificData)
	{
		switch (infoType)
		{
		case SymbolInfoTypes::FixedPosition:
			inUse.insert(symbol);
			symbolsData[symbol].computedPosition = specificData.fixedPosition;
			symbolsData[symbol].precomputedPosition = true;
			inUse.erase(symbol);
			break;
		case SymbolInfoTypes::Offset:
			if (!inUse.contains(specificData.offsetFrom.fromSymbol))
			{
				Vector2Int otherPosition;
				inUse.insert(symbol);
				if (GetPosition(referencedBy, inUse, symbolsData, specificData.offsetFrom.fromSymbol, otherPosition, cheat))
				{
					symbolsData[symbol].computedPosition =
						specificData.offsetFrom.offset +
						otherPosition;
					symbolsData[symbol].precomputedPosition = true;
				}
				inUse.erase(symbol);

			}
			break;
		case SymbolInfoTypes::Between:
		{
			if (!inUse.contains(specificData.betweenSymbols.symbolA) && !inUse.contains(specificData.betweenSymbols.symbolB))
			{
				Vector2Int positionA;
				Vector2Int positionB;

				inUse.insert(symbol);
				if (GetPosition(referencedBy, inUse, symbolsData, specificData.betweenSymbols.symbolA, positionA, cheat) && GetPosition(referencedBy, inUse, symbolsData, specificData.betweenSymbols.symbolB, positionB, cheat))
				{
					Vector2Int middle = positionA + positionB;
					middle.y /= 2;
					middle.x /= 2;

					symbolsData[symbol].computedPosition = middle;
					symbolsData[symbol].precomputedPosition = true;
				}
				inUse.erase(symbol);
			}
		}
		break;
		}
	}

	if (!symbolsData[symbol].precomputedPosition)
		return TryComputeIndirectly(referencedBy, inUse, symbolsData, symbol, outPosition, cheat);

	if (cheat)
	{
		if (!symbolsData[symbol].precomputedPosition)
		{
			SymbolData newData;
			SymbolSpecificData specific;
			specific.fixedPosition = Vector2Int(0, 0);
			newData.specificData.emplace_back(SymbolInfoTypes::FixedPosition, specific);
			symbolsData[symbol] = newData;

			return true;
		}
	}

	if (symbolsData[symbol].precomputedPosition)
		outPosition = symbolsData[symbol].computedPosition;
	return symbolsData[symbol].precomputedPosition;
}

int main()
{
	unordered_map<string, unordered_set<string>> referencedBy;
	unordered_set<string> inUse;
	unordered_map<string, SymbolData> symbolsData;
	
	vector<string> encounteredMainSymbols;
	unordered_set<string> allEncounteredSymbols;


	ifstream fin("input.txt");
	string inputLine;
	while (getline(fin, inputLine))
	{
		stringstream lineSteam;
		lineSteam << inputLine;

		string symbol, is, where;
		lineSteam >> symbol >> is >> where;

		if (!symbolsData.contains(symbol))
		{
			symbolsData[symbol] = SymbolData();
			encounteredMainSymbols.push_back(symbol);
		}
		allEncounteredSymbols.insert(symbol);


		auto& data = symbolsData[symbol];

		SymbolInfoTypes type;
		SymbolSpecificData specificData;
		if (where == "at")
		{
			char comma;
			Vector2Int coords;
			lineSteam >> coords.y >> comma >> coords.x;
			specificData.fixedPosition = coords;

			type = SymbolInfoTypes::FixedPosition;
		} 
		else if (where == "between")
		{
			string symbolA, dummy, symbolB;
			lineSteam >> symbolA >> dummy >> symbolB;
			specificData.betweenSymbols = { symbolA, symbolB };

			if (!referencedBy.contains(symbolA))
				referencedBy[symbolA] = unordered_set<string>();
			if (!referencedBy.contains(symbolB))
				referencedBy[symbolB] = unordered_set<string>();

			referencedBy[symbolA].insert(symbol);
			referencedBy[symbolB].insert(symbol);

			allEncounteredSymbols.insert(symbolA);
			allEncounteredSymbols.insert(symbolB);

			type = SymbolInfoTypes::Between;
		}
		else
		{
			char comma;
			Vector2Int offset;
			stringstream whereStream;
			whereStream << where;
			whereStream >> offset.y >> comma >> offset.x;

			string from, symbolA;
			lineSteam >> from >> symbolA;

			specificData.offsetFrom = { offset, symbolA };

			type = SymbolInfoTypes::Offset;

			if (!referencedBy.contains(symbolA))
				referencedBy[symbolA] = unordered_set<string>();

			referencedBy[symbolA].insert(symbol);
			allEncounteredSymbols.insert(symbolA);
		}
		data.specificData.push_back(make_pair(type, specificData));
	}
	fin.close();

	// TODO: Sort so first are fixed positions

	for (auto& symbol : encounteredMainSymbols)
	{
		ranges::sort(symbolsData[symbol].specificData.begin(), symbolsData[symbol].specificData.end(), [&](const auto& a, const auto& b)
		{
			return static_cast<int>(a.first) < static_cast<int>(b.first);
		});
	}

	Vector2Int shovelPosition;
	if (GetPosition(referencedBy, inUse, symbolsData, "SHOVEL", shovelPosition, false))
		cout << shovelPosition.y << "," << shovelPosition.x << '\n';

	// TODO: Sistem ecuatii
	Vector2Int xPosition;
	int previousFailed = allEncounteredSymbols.size();
	bool showedAll = false;
	while (!GetPosition(referencedBy, inUse, symbolsData, "X", xPosition, false))
	{
		Vector2Int dummy;
		int currentFailed = 0;
		for (auto& symbol : allEncounteredSymbols)
		{
			if (!GetPosition(referencedBy, inUse, symbolsData, symbol, dummy, showedAll))
				currentFailed++;
		}

		if (currentFailed == previousFailed && !showedAll)
		{
			vector<string> failedSymbols;
			for (auto& symbol : allEncounteredSymbols)
			{
				if (!GetPosition(referencedBy, inUse, symbolsData, symbol, dummy, false))
				{
					//cout << symbol << " ";
					failedSymbols.push_back(symbol);
				}
			}

			for (auto& symbol : failedSymbols)
			{
				SymbolData newData;
				SymbolSpecificData specific;
				specific.fixedPosition = Vector2Int(0, 0);
				newData.specificData.emplace_back(SymbolInfoTypes::FixedPosition, specific);
				symbolsData[symbol] = newData;
			}

			showedAll = true;
		}

		previousFailed = currentFailed;
	}
	cout << xPosition.y << "," << xPosition.x << '\n';

	/*
	auto g = GetPosition(symbolsData, "G");
	auto i = GetPosition(symbolsData, "I");


	set<pair<int, int>> locationsOfSymbols;
	set<int> encounteredCoordsSet;
	//unordered_map<int, int> coordsRemapping;

	//int maxFoundY = 0;
	//int maxFoundX = 0;
	for (const auto& symbol : symbolsData | views::keys)
	{
		auto position = GetPosition(symbolsData, symbol);
		locationsOfSymbols.insert(position.ToPair());

		encounteredCoordsSet.insert(position.y);
		encounteredCoordsSet.insert(position.x);

		//maxFoundY = max(maxFoundY, position.y);
		//maxFoundX = max(maxFoundX, position.x);
	}

	vector<int> sortedCoords;
	for (auto& coord : encounteredCoordsSet)
		sortedCoords.push_back(coord);

	set<int> coordsDifferences;
	for (int i = 0; i < sortedCoords.size() - 1; i++)
		coordsDifferences.insert(sortedCoords[i + 1] - sortedCoords[i]);
	
	unordered_map<int, int> coordsDifferencesRemapping;
	int maxCoordsDifference = 1;
	for (const auto& diff : coordsDifferences)
		coordsDifferencesRemapping[diff] = maxCoordsDifference++;

	unordered_map<int, int> coordsRemapping;
	unordered_map<int, int> reverseCoordsRemapping;
	int currentRemappedCoord = 0;
	for (int i = 0; i < sortedCoords.size(); i++)
	{
		coordsRemapping[sortedCoords[i]] = currentRemappedCoord;
		reverseCoordsRemapping[currentRemappedCoord] = sortedCoords[i];
		if (i < sortedCoords.size() - 1)
			currentRemappedCoord += coordsDifferencesRemapping[sortedCoords[i + 1] - sortedCoords[i]];
	}

	//int maxCoord = 0;
	//for (auto& coord : encounteredCoordsSet)
	//	coordsRemapping[coord] = maxCoord++;

	//Vector2Int giantXCoordinates;
	//int giantXMaxOffset = 0;

	set<pair<int, int>> adjustedLocations;
	for (auto& location : locationsOfSymbols)
		adjustedLocations.insert(make_pair(coordsRemapping[location.first], coordsRemapping[location.second]));

	//ofstream mapOut("output.txt");
	//for (int y = 0; y <= currentRemappedCoord; y++)
	//{
	//	for (int x = 0; x <= currentRemappedCoord; x++)
	//	{
	//		mapOut << (adjustedLocations.contains(make_pair(y, x)) ? "X" : ".");
	//	}
	//	mapOut << '\n';
	//}
	//mapOut.close();

	for (const auto& symbol : symbolsData | views::keys)
	{
		int maxOffset = 0;
		int stride = 0;
//		int maxIterations = -1;
		vector<Vector2Int> founds;

		auto startingPosition = GetPosition(symbolsData, symbol);
		startingPosition = Vector2Int(coordsRemapping[startingPosition.y], coordsRemapping[startingPosition.x]);
		int successfulFounds = 0;
		for (int tryOffset = 1; tryOffset <= currentRemappedCoord; tryOffset++)
		{
			auto nextPosition = startingPosition + Vector2Int(tryOffset, tryOffset);
			if (adjustedLocations.contains(make_pair(nextPosition.y, nextPosition.x)))
			{
				successfulFounds++;
				founds.push_back(nextPosition);
			}
		
		}

		if (successfulFounds < 2)
			continue;

		successfulFounds = 0;
		
		Vector2Int centerFound = founds[0];
		for (int tryOffset = 1; tryOffset <= currentRemappedCoord; tryOffset++)
		{
			auto nextPosition = centerFound + Vector2Int(-tryOffset, tryOffset);
			if (adjustedLocations.contains(make_pair(nextPosition.y, nextPosition.x)))
				successfulFounds++;
		}

		if (successfulFounds != 1)
			continue;

		successfulFounds = 0;

		for (int tryOffset = 1; tryOffset <= currentRemappedCoord; tryOffset++)
		{
			auto nextPosition = centerFound + Vector2Int(tryOffset, -tryOffset);
			if (adjustedLocations.contains(make_pair(nextPosition.y, nextPosition.x)))
				successfulFounds++;
			
		}

		if (successfulFounds != 1)
			continue;

		const auto reverseRemappedGiantX = Vector2Int(reverseCoordsRemapping[centerFound.y], reverseCoordsRemapping[centerFound.x]);
		cout << reverseRemappedGiantX.y << "," << reverseRemappedGiantX.x << '\n';
		
		//bool foundX = true;
		//auto halfwayOffset = maxOffset / 2;
		//auto halfwayPoint = startingPosition + Vector2Int(halfwayOffset, halfwayOffset);
		//for (int offset = stride; offset <= halfwayOffset; offset += stride)
		//{
		//	if (!adjustedLocations.contains((halfwayPoint + Vector2Int(-offset, offset)).ToPair()) ||
		//		!adjustedLocations.contains((halfwayPoint + Vector2Int(offset, -offset)).ToPair()))
		//	{
		//		foundX = false;
		//		break;
		//	}
		//}

		//if (foundX)
		//{
		//	//
		//	if (giantXMaxOffset < maxOffset)
		//	{
		//		giantXMaxOffset = maxOffset;
		//		giantXCoordinates = halfwayPoint;

		//		auto reverseRemappedGiantX = Vector2Int(reverseCoordsRemapping[giantXCoordinates.y], reverseCoordsRemapping[giantXCoordinates.x]);
		//		cout << reverseRemappedGiantX.y << "," << reverseRemappedGiantX.x << '\n';
		//	}
		//}
	}



	//Vector2Int giantXCoordinates;
	//int giantXMaxOffset = 0;

	//for (const auto& symbol : symbolsData | views::keys)
	//{
	//	int maxOffset = 0;
	//	int stride = 0;
	//	int maxIterations = 0;
	//	auto startingPosition = GetPosition(symbolsData, symbol);
	//	startingPosition = Vector2Int(yRemapping[startingPosition.y], xRemapping[startingPosition.x]);
	//	for (int tryOffset = 1; tryOffset < max(maxY, maxX); tryOffset++)
	//	{
	//		for (int offset = tryOffset, iterations = 0; true; offset += tryOffset, iterations++)
	//		{
	//			auto nextPosition = startingPosition + Vector2Int(offset, offset);
	//			if (adjustedLocations.contains(make_pair(nextPosition.y, nextPosition.x)))
	//			{
	//				stride = tryOffset;
	//				maxOffset = offset;
	//				maxIterations = iterations;
	//			}
	//			else
	//			{
	//				break;
	//			}
	//		}
	//	}
	//	if (maxOffset <= 1)
	//		continue;

	//	cout << " " << maxOffset << " " << maxIterations << endl;

	//	//bool foundX = true;
	//	//auto halfwayOffset = maxOffset / 2;
	//	//auto halfwayPoint = startingPosition + Vector2Int(halfwayOffset, halfwayOffset);
	//	//for (int offset = stride; offset <= halfwayOffset; offset += stride)
	//	//{
	//	//	if (!adjustedLocations.contains((halfwayPoint + Vector2Int(-offset, offset)).ToPair()) ||
	//	//		!adjustedLocations.contains((halfwayPoint + Vector2Int(offset, -offset)).ToPair()))
	//	//	{
	//	//		foundX = false;
	//	//		break;
	//	//	}
	//	//}

	//	//if (foundX)
	//	//{
	//	//	if (giantXMaxOffset < maxOffset)
	//	//	{
	//	//		giantXMaxOffset = maxOffset;
	//	//		giantXCoordinates = halfwayPoint;
	//	//	}
	//	//}
	//}

	//cout << giantXCoordinates.y << "," << giantXCoordinates.y << endl;

	//	set<pair<int, int>> currentlyExplored;
	//	queue<Vector2Int> exploreQueue;
	//	exploreQueue.push(startingPosition);
	//	currentlyExplored.insert(startingPosition.ToPair());

	//	static int dy[] = {-1, 0, 1, 0,  -1, -1, 1,  1};
	//	static int dx[] = { 0, 1, 0, -1, -1,  1, -1, 1 };

	//	int explored = 1;

	//	while (!exploreQueue.empty())
	//	{
	//		auto currentPosition = exploreQueue.front();
	//		exploreQueue.pop();

	//		for (int i = 0; i < 8; i++)
	//		{
	//			Vector2Int otherPosition = currentPosition + Vector2Int(dy[i], dx[i]);

	//			if (!adjustedLocations.contains(otherPosition.ToPair()))
	//				continue;

	//			if (currentlyExplored.contains(otherPosition.ToPair()))
	//				continue;

	//			exploreQueue.push(otherPosition);
	//			currentlyExplored.insert(otherPosition.ToPair());
	//			explored++;
	//		}
	//	}

	//	cout << explored << endl;
	//}

	//auto xPosition = GetPosition(symbolsData, "X");
	//cout << xPosition.y << "," << xPosition.x << '\n';
	*/

	return 0;
}