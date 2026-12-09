#include <iostream>
#include <fstream>

#include <vector>
#include <set>
#include <queue>
#include <unordered_set>

using namespace std;

enum class CellTypes
{
	Obstruction,
	DamagedTrace,

	VerticalTrace,
	HorizontalTrace,

	BelowRight,
	BelowLeft,
	AboveRight,
	AboveLeft,

	Count
};

struct CellInfo
{
	CellTypes type;
};

uint64_t GetBaseMicroseconds(const CellTypes type)
{
	if (type == CellTypes::VerticalTrace)
		return 2;
	if (type == CellTypes::HorizontalTrace)
		return 3;
	if (type == CellTypes::BelowRight)
		return 5;
	if (type == CellTypes::BelowLeft)
		return 7;
	if (type == CellTypes::AboveRight)
		return 11;
	if (type == CellTypes::AboveLeft)
		return 13;

	return 0;
}

bool ValidBoardPosition(const vector<vector<CellInfo>>& board, const pair<int, int>& position)
{
	if (position.first < 0 || position.first >= board.size() ||
		position.second < 0 || position.second >= board[0].size())
		return false;

	return true;
}

bool CanPlace(
	const vector<vector<CellInfo>>& board, 
	const CellTypes                 cellType, 
	const pair<int, int>&           position)
{
	if (cellType == CellTypes::Obstruction || cellType == CellTypes::DamagedTrace)
		return false;

	if (board[position.first][position.second].type != CellTypes::DamagedTrace)
		return false;

	pair<int, int> topNeighbor = make_pair(position.first - 1, position.second);
	pair<int, int> rightNeighbor = make_pair(position.first, position.second + 1);
	pair<int, int> bottomNeighbor = make_pair(position.first + 1, position.second);
	pair<int, int> leftNeighbor = make_pair(position.first, position.second - 1);


	switch (cellType)
	{
	case CellTypes::VerticalTrace:
	{
		if (ValidBoardPosition(board, topNeighbor) && ValidBoardPosition(board, bottomNeighbor))
		{
			auto topBoardType    = board[topNeighbor.first][topNeighbor.second].type;
			auto bottomBoardType = board[bottomNeighbor.first][bottomNeighbor.second].type;
			if ((topBoardType    == CellTypes::VerticalTrace || topBoardType    == CellTypes::BelowRight || topBoardType    == CellTypes::BelowLeft  || topBoardType    == CellTypes::DamagedTrace) &&
				(bottomBoardType == CellTypes::VerticalTrace || bottomBoardType == CellTypes::AboveLeft  || bottomBoardType == CellTypes::AboveRight || bottomBoardType == CellTypes::DamagedTrace))
			{
				if (ValidBoardPosition(board, leftNeighbor))
				{
					auto leftBoardType = board[leftNeighbor.first][leftNeighbor.second].type;
					if (leftBoardType == CellTypes::HorizontalTrace || leftBoardType == CellTypes::BelowRight || leftBoardType == CellTypes::AboveRight)
						return false;
				}

				if (ValidBoardPosition(board, rightNeighbor))
				{
					auto rightBoardType = board[rightNeighbor.first][rightNeighbor.second].type;
					if (rightBoardType == CellTypes::HorizontalTrace || rightBoardType == CellTypes::BelowLeft || rightBoardType == CellTypes::AboveLeft)
						return false;
				}

				return true;
			}
		}
		return false;
	}
	case CellTypes::HorizontalTrace:
	{
		if (ValidBoardPosition(board, leftNeighbor) && ValidBoardPosition(board, rightNeighbor))
		{
			auto leftBoardType = board[leftNeighbor.first][leftNeighbor.second].type;
			auto rightBoardType = board[rightNeighbor.first][rightNeighbor.second].type;
			if ((leftBoardType  == CellTypes::HorizontalTrace || leftBoardType  == CellTypes::BelowRight || leftBoardType == CellTypes::AboveRight || leftBoardType  == CellTypes::DamagedTrace) && 
				(rightBoardType == CellTypes::HorizontalTrace || rightBoardType == CellTypes::BelowLeft  || rightBoardType == CellTypes::AboveLeft || rightBoardType == CellTypes::DamagedTrace))
			{
				if (ValidBoardPosition(board, topNeighbor))
				{
					auto topBoardType = board[topNeighbor.first][topNeighbor.second].type;
					if (topBoardType == CellTypes::VerticalTrace || topBoardType == CellTypes::BelowRight || topBoardType == CellTypes::BelowLeft)
						return false;
				}
				if (ValidBoardPosition(board, bottomNeighbor))
				{
					auto bottomBoardType = board[bottomNeighbor.first][bottomNeighbor.second].type;
					if (bottomBoardType == CellTypes::VerticalTrace || bottomBoardType == CellTypes::AboveLeft || bottomBoardType == CellTypes::AboveRight)
						return false;
				}

				return true;
			}
		}
		return false;
	}
	case CellTypes::BelowRight:
	{
		if (ValidBoardPosition(board, rightNeighbor) && ValidBoardPosition(board, bottomNeighbor))
		{
			auto rightBoardType = board[rightNeighbor.first][rightNeighbor.second].type;
			auto bottomBoardType = board[bottomNeighbor.first][bottomNeighbor.second].type;

			if ((bottomBoardType == CellTypes::VerticalTrace || bottomBoardType == CellTypes::AboveLeft || bottomBoardType == CellTypes::AboveRight || bottomBoardType == CellTypes::DamagedTrace) &&
				(rightBoardType == CellTypes::HorizontalTrace || rightBoardType == CellTypes::BelowLeft || rightBoardType == CellTypes::AboveLeft || rightBoardType == CellTypes::DamagedTrace))
			{
				if (ValidBoardPosition(board, leftNeighbor))
				{
					auto leftBoardType = board[leftNeighbor.first][leftNeighbor.second].type;
					if (leftBoardType == CellTypes::HorizontalTrace || leftBoardType == CellTypes::BelowRight || leftBoardType == CellTypes::AboveRight)
						return false;
				}
				if (ValidBoardPosition(board, topNeighbor))
				{
					auto topBoardType = board[topNeighbor.first][topNeighbor.second].type;
					if (topBoardType == CellTypes::VerticalTrace || topBoardType == CellTypes::BelowRight || topBoardType == CellTypes::BelowLeft)
						return false;
				}
				return true;
			}
		}
		return false;
	}
	case CellTypes::BelowLeft:
	{
		if (ValidBoardPosition(board, leftNeighbor) && ValidBoardPosition(board, bottomNeighbor))
		{
			auto leftBoardType = board[leftNeighbor.first][leftNeighbor.second].type;
			auto bottomBoardType = board[bottomNeighbor.first][bottomNeighbor.second].type;

			if ((bottomBoardType == CellTypes::VerticalTrace || bottomBoardType == CellTypes::AboveLeft  || bottomBoardType == CellTypes::AboveRight || bottomBoardType == CellTypes::DamagedTrace) &&
				(leftBoardType == CellTypes::HorizontalTrace || leftBoardType   == CellTypes::BelowRight || leftBoardType   == CellTypes::AboveRight || leftBoardType   == CellTypes::DamagedTrace))
			{
				if (ValidBoardPosition(board, rightNeighbor))
				{
					auto rightBoardType = board[rightNeighbor.first][rightNeighbor.second].type;
					if (rightBoardType == CellTypes::HorizontalTrace || rightBoardType == CellTypes::BelowLeft || rightBoardType == CellTypes::AboveLeft)
						return false;
				}

				if (ValidBoardPosition(board, topNeighbor))
				{
					auto topBoardType = board[topNeighbor.first][topNeighbor.second].type;
					if (topBoardType == CellTypes::VerticalTrace || topBoardType == CellTypes::BelowRight || topBoardType == CellTypes::BelowLeft)
						return false;
				}

				return true;
			}
		}
		return false;
	}
	case CellTypes::AboveRight:
	{
		if (ValidBoardPosition(board, rightNeighbor) && ValidBoardPosition(board, topNeighbor))
		{
			auto rightBoardType = board[rightNeighbor.first][rightNeighbor.second].type;
			auto topBoardType = board[topNeighbor.first][topNeighbor.second].type;

			if ((topBoardType   == CellTypes::VerticalTrace   || topBoardType   == CellTypes::BelowRight || topBoardType   == CellTypes::BelowLeft || topBoardType   == CellTypes::DamagedTrace) &&
				(rightBoardType == CellTypes::HorizontalTrace || rightBoardType == CellTypes::BelowLeft  || rightBoardType == CellTypes::AboveLeft || rightBoardType == CellTypes::DamagedTrace))
			{
				if (ValidBoardPosition(board, leftNeighbor))
				{
					auto leftBoardType = board[leftNeighbor.first][leftNeighbor.second].type;
					if (leftBoardType == CellTypes::HorizontalTrace || leftBoardType == CellTypes::BelowRight || leftBoardType == CellTypes::AboveRight)
						return false;
				}
				if (ValidBoardPosition(board, bottomNeighbor))
				{
					auto bottomBoardType = board[bottomNeighbor.first][bottomNeighbor.second].type;
					if (bottomBoardType == CellTypes::VerticalTrace || bottomBoardType == CellTypes::AboveLeft || bottomBoardType == CellTypes::AboveRight)
						return false;
				}

				return true;
			}
		}
		return false;
	}
	case CellTypes::AboveLeft:
	{
		if (ValidBoardPosition(board, leftNeighbor) && ValidBoardPosition(board, topNeighbor))
		{
			auto leftBoardType = board[leftNeighbor.first][leftNeighbor.second].type;
			auto topBoardType = board[topNeighbor.first][topNeighbor.second].type;

			if ((topBoardType  == CellTypes::VerticalTrace   || topBoardType  == CellTypes::BelowRight || topBoardType  == CellTypes::BelowLeft  || topBoardType  == CellTypes::DamagedTrace) &&
				(leftBoardType == CellTypes::HorizontalTrace || leftBoardType == CellTypes::BelowRight || leftBoardType == CellTypes::AboveRight || leftBoardType == CellTypes::DamagedTrace))
			{
				if (ValidBoardPosition(board, rightNeighbor))
				{
					auto rightBoardType = board[rightNeighbor.first][rightNeighbor.second].type;
					if (rightBoardType == CellTypes::HorizontalTrace || rightBoardType == CellTypes::BelowLeft || rightBoardType == CellTypes::AboveLeft)
						return false;
				}

				if (ValidBoardPosition(board, bottomNeighbor))
				{
					auto bottomBoardType = board[bottomNeighbor.first][bottomNeighbor.second].type;
					if (bottomBoardType == CellTypes::VerticalTrace || bottomBoardType == CellTypes::AboveLeft || bottomBoardType == CellTypes::AboveRight)
						return false;
				}

				return true;
			}
		}
		return false;
	}
	}

	return false;
}

uint64_t ComputeMicroseconds(const vector<vector<CellInfo>>& board)
{
	uint64_t total = 0;
	for (int i = 0; i < board.size(); i++)
	{
		for (int j = 0; j < board.size(); j++)
		{
			auto baseMicroseconds = GetBaseMicroseconds(board[i][j].type);
			auto multiplier = 1 + static_cast<uint64_t>(i) + static_cast<uint64_t>(j) * 1000;

			total += baseMicroseconds * multiplier;
		}
	}

	return total;
}

bool ExploreClosedLoop(
	const vector<vector<CellInfo>>& board, 
	      vector<vector<bool>>&     visited, 
	      pair<int, int>            startingPosition)
{
	if (board[startingPosition.first][startingPosition.second].type == CellTypes::Obstruction ||
		board[startingPosition.first][startingPosition.second].type == CellTypes::DamagedTrace)
		return false;
	
	set<pair<int, int>> localVisited;

	queue<pair<int, int>> exploreQueue;
	exploreQueue.push(startingPosition);
	localVisited.insert(startingPosition);
	visited[startingPosition.first][startingPosition.second] = true;

	while (!exploreQueue.empty())
	{
		auto currentPos = exploreQueue.front();
		exploreQueue.pop();

		vector<pair<int, int>> nextToExplore;

		switch (board[currentPos.first][currentPos.second].type)
		{
		case CellTypes::VerticalTrace:
			nextToExplore.emplace_back(currentPos.first - 1, currentPos.second);
			nextToExplore.emplace_back(currentPos.first + 1, currentPos.second);
			break;
		case CellTypes::HorizontalTrace:
			nextToExplore.emplace_back(currentPos.first, currentPos.second - 1);
			nextToExplore.emplace_back(currentPos.first, currentPos.second + 1);
			break;
		case CellTypes::BelowRight:
			nextToExplore.emplace_back(currentPos.first + 1, currentPos.second);
			nextToExplore.emplace_back(currentPos.first, currentPos.second + 1);
			break;
		case CellTypes::BelowLeft:
			nextToExplore.emplace_back(currentPos.first + 1, currentPos.second);
			nextToExplore.emplace_back(currentPos.first, currentPos.second - 1);
			break;
		case CellTypes::AboveRight:
			nextToExplore.emplace_back(currentPos.first - 1, currentPos.second);
			nextToExplore.emplace_back(currentPos.first, currentPos.second + 1);
			break;
		case CellTypes::AboveLeft:
			nextToExplore.emplace_back(currentPos.first - 1, currentPos.second);
			nextToExplore.emplace_back(currentPos.first, currentPos.second - 1);
			break;
		}

		for (auto& next : nextToExplore)
		{
			if (ValidBoardPosition(board, next))
			{
				if (!localVisited.contains(next))
				{
					if (board[next.first][next.second].type != CellTypes::Obstruction &&
						board[next.first][next.second].type != CellTypes::DamagedTrace)
					{
						exploreQueue.push(next);
						visited[next.first][next.second] = true;
						localVisited.insert(next);
					}
					else
					{
						return false;
					}
				}
			}
		}
	}

	return true;
}

int ClosedLoopsCount(const bool finalIteration, const vector<vector<CellInfo>>& board, vector<vector<bool>>& visited)
{
	int closedLoops = 0;

	for (int i = 0; i < board.size(); i++)
		fill(visited[i].begin(), visited[i].end(), false);

	for (int i = 0; i < board.size(); i++)
	{
		for (int j = 0; j < board[0].size(); j++)
		{
			if (visited[i][j])
				continue;

			closedLoops += ExploreClosedLoop(board, visited, make_pair(i, j)) ? 1 : 0;
			if ((closedLoops >= 2 && finalIteration) || (closedLoops >= 1 && !finalIteration)) // We don't care more than that actually
				return closedLoops;
		}
	}

	return closedLoops;
}

void Backtr(int index, const vector<pair<int, int>> toSolvePositions, vector<vector<bool>>& visited, vector<vector<CellInfo>>& board)
{
	bool finalIteration = index == toSolvePositions.size();
	int closedLoopsCount = ClosedLoopsCount(finalIteration, board, visited);
	// TODO: Count closed loops and if there are too many, break
	if (closedLoopsCount >= 1 && !finalIteration)
		return;

	if (finalIteration)
	{
		if (closedLoopsCount >= 2)
			return;

		cout << ComputeMicroseconds(board) << '\n';
	}
	else
	{
		const auto currentGridPosition = toSolvePositions[index];

		for (int cellType = 0; cellType < static_cast<int>(CellTypes::Count); cellType++)
		{
			if (CanPlace(board, static_cast<CellTypes>(cellType), currentGridPosition))
			{
				board[currentGridPosition.first][currentGridPosition.second].type = static_cast<CellTypes>(cellType);

				Backtr(index + 1, toSolvePositions, visited, board);
				board[currentGridPosition.first][currentGridPosition.second].type = CellTypes::DamagedTrace;
			}
		}
	}
}

int main()
{
	vector<vector<CellInfo>> board;
	set<pair<int, int>> toSolve;

	ifstream fin("input.txt");
	string currentLine;
	int lineIndex = 0;
	while (fin >> currentLine)
	{
		vector<CellInfo> currentBoardLine;

		int chrIndex = 0;
		for (auto& chr : currentLine)
		{
			CellInfo currentCell;
			switch (chr)
			{
			case '#':
				currentCell.type = CellTypes::Obstruction;
				break;
			case '.':
				currentCell.type = CellTypes::DamagedTrace;
				break;
			case '|':
				currentCell.type = CellTypes::VerticalTrace;
				break;
			case '-':
				currentCell.type = CellTypes::HorizontalTrace;
				break;
			case 'F':
				currentCell.type = CellTypes::BelowRight;
				break;
			case '7':
				currentCell.type = CellTypes::BelowLeft;
				break;
			case 'L':
				currentCell.type = CellTypes::AboveRight;
				break;
			case 'J':
				currentCell.type = CellTypes::AboveLeft;
				break;
			}

			if (currentCell.type == CellTypes::DamagedTrace)
				toSolve.insert(make_pair(lineIndex, chrIndex));

			currentBoardLine.push_back(currentCell);
			chrIndex++;
		}
		board.push_back(currentBoardLine);
		lineIndex++;
	}
	fin.close();

	bool stillSolving = true;
	while (stillSolving)
	{
		vector<pair<int, int>> iterationSolvedPositions;

		for (auto& toSolvePos : toSolve)
		{
			vector<CellTypes> solveVariants;
			for (int cellType = 0; cellType < static_cast<int>(CellTypes::Count); cellType++)
			{
				if (CanPlace(board, static_cast<CellTypes>(cellType), toSolvePos))
					solveVariants.push_back(static_cast<CellTypes>(cellType));
			}

			if (solveVariants.size() == 1)
			{
				board[toSolvePos.first][toSolvePos.second].type = solveVariants[0];
				iterationSolvedPositions.push_back(toSolvePos);
			}
		}

		if (iterationSolvedPositions.empty())
			stillSolving = false;

		for (auto& solvedPos : iterationSolvedPositions)
			toSolve.erase(solvedPos);
	}

	cout << ComputeMicroseconds(board) << '\n';

	vector<pair<int, int>> toSolveVec;
	for (const auto& pos : toSolve)
		toSolveVec.push_back(pos);

	vector<bool> falseLine(board[0].size(), false);
	vector<vector<bool>> visited(board.size(), falseLine);

	Backtr(0, toSolveVec, visited, board);

	return 0;
}