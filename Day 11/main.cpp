#include <iostream>
#include <fstream>

#include <string>
#include <sstream>
#include <unordered_set>
#include <vector>
#include <algorithm>

using namespace std;

constexpr int64_t INF       = std::numeric_limits<int64_t>::max() / 2;
constexpr int64_t MINUS_INF = std::numeric_limits<int64_t>::min() / 2;


enum class InstructionTerm
{
	Accumulator,
	Constant
};

enum class OperationSign
{
	Plus,
	Minus
};

enum class ConditionTypes
{
	None,
	Less,
	Greater
};

struct OperationDescription
{
	InstructionTerm termA;
	InstructionTerm termB;
	OperationSign   sign;

	int64_t constantA;
	int64_t constantB;

	OperationDescription();

	void    Execute(int64_t&)          const;
	int64_t GetInputForOutput(int64_t) const;
};

struct ConditionDescription
{
	InstructionTerm termA;
	InstructionTerm termB;
	ConditionTypes conditionType;

	int64_t constantA;
	int64_t constantB;

	ConditionDescription();

	bool EvaluateCondition(int64_t) const;
};

struct IntervalForOutput
{
	int64_t intervalStart;
	int64_t intervalEnd;

	int64_t count;

	IntervalForOutput(int64_t = 0, int64_t = 0, int64_t = 0);
};

struct BranchingInterval
{
	int64_t intervalStart;
	int64_t intervalEnd;

	bool reverseEvaluate;
	BranchingInterval(int64_t = 0, int64_t = 0, bool = false);
};

struct Instruction
{
	OperationDescription operation;
	ConditionDescription condition;

	Instruction();

	void Execute(int64_t&) const;
	int  GetInputsForOutput(int64_t, int64_t&, int64_t&) const;
	void GetPreviousIntervals(vector<IntervalForOutput>&);

private:

	void GetBranchingIntervals(vector<BranchingInterval>&);
};

OperationDescription::OperationDescription() :
	termA(InstructionTerm::Constant),
	termB(InstructionTerm::Constant),
	sign(OperationSign::Plus),
	constantA(0),
	constantB(0)
{	
}

void OperationDescription::Execute(int64_t& accumulator) const
{
	int64_t a = termA == InstructionTerm::Accumulator ? accumulator : constantA;
	int64_t b = termB == InstructionTerm::Accumulator ? accumulator : constantB;

	accumulator = a + (b * (sign == OperationSign::Plus ? 1 : -1));
}

int64_t OperationDescription::GetInputForOutput(const int64_t output) const
{
	if (termA == InstructionTerm::Accumulator)
		return output - (constantB * (sign == OperationSign::Plus ? 1 : -1));

	if (termB == InstructionTerm::Accumulator)
		return (constantA - output) * (sign == OperationSign::Minus ? 1 : -1);

	return 0;
}

ConditionDescription::ConditionDescription() :
	termA(InstructionTerm::Constant),
	termB(InstructionTerm::Constant),
	conditionType(ConditionTypes::None),
	constantA(0),
	constantB(0)
{
}

bool ConditionDescription::EvaluateCondition(const int64_t accumulator) const
{
	if (conditionType == ConditionTypes::None)
		return true;

	int64_t a = termA == InstructionTerm::Accumulator ? accumulator : constantA;
	int64_t b = termB == InstructionTerm::Accumulator ? accumulator : constantB;

	if (conditionType == ConditionTypes::Less && a < b)
		return true;

	if (conditionType == ConditionTypes::Greater && a > b)
		return true;

	return false;
}

IntervalForOutput::IntervalForOutput(
	const int64_t s,
	const int64_t e,
	const int64_t c) :
	intervalStart(s),
	intervalEnd(e),
	count(c)
{
}


BranchingInterval::BranchingInterval(const int64_t s, const int64_t e, const bool eval) :
	intervalStart(s),
	intervalEnd(e),
	reverseEvaluate(eval)
{
}

Instruction::Instruction() :
	operation(OperationDescription()),
	condition(ConditionDescription())
{
}

void Instruction::Execute(int64_t& accumulator) const
{
	if (!condition.EvaluateCondition(accumulator))
		return;

	operation.Execute(accumulator);
}

int Instruction::GetInputsForOutput(const int64_t outputAccumulator, int64_t& output0, int64_t& output1) const
{
	int outputsCount = 0;

	int64_t inputForExecution = operation.GetInputForOutput(outputAccumulator);
	int64_t accumulatorUnchanged = outputAccumulator;

	if (inputForExecution == accumulatorUnchanged)
	{
		output0 = inputForExecution;
		outputsCount++;
		return outputsCount;
	}

	if (condition.conditionType == ConditionTypes::None)
	{
		output0 = inputForExecution;
		outputsCount++;
		return outputsCount;
	}

	if (condition.EvaluateCondition(inputForExecution))
	{
		output0 = inputForExecution;
		outputsCount++;
	}
	if (!condition.EvaluateCondition(accumulatorUnchanged))
	{
		if (outputsCount == 0)
			output0 = accumulatorUnchanged;
		else
			output1 = accumulatorUnchanged;
		outputsCount++;
	}

	return outputsCount;
}

void Instruction::GetPreviousIntervals(vector<IntervalForOutput>& intervals)
{
	vector<IntervalForOutput> newIntervals;

	pair<int64_t, int64_t> specialInterval;
	int64_t specialIntervalMultiplier;
	if (!GetSpecialBranchingInterval(specialInterval, specialIntervalMultiplier))
	{
		for (auto& oldInterval : intervals)
		{
			int64_t end1, end2, dummy;
			GetInputsForOutput(oldInterval.intervalStart, end1, dummy);
			GetInputsForOutput(oldInterval.intervalEnd, end2, dummy);

			IntervalForOutput newInterval(min(end1, end2), max(end1, end2), oldInterval.count);
			newIntervals.push_back(newInterval);
		}
	}
	else
	{
		for (auto& oldInterval : intervals)
		{

		}
	}

	intervals = newIntervals;
	ranges::sort(intervals.begin(), intervals.end(), [&](const IntervalForOutput& a, const IntervalForOutput& b)
	{
		return a.intervalStart < b.intervalStart;
	});
	// TODO: Then merge the similar intervals with same counts!!
}

void Instruction::GetBranchingIntervals(vector<BranchingInterval>& result)
{
	if (condition.conditionType == ConditionTypes::None)
		return;

	// a - 4 if a < 5
	// 0 1 2 3 4 5 6 7 8 9 10
	// 1 0 0 0 0 1 1 1 1 1 1  

	int64_t constantConditionTerm  = condition.termA == InstructionTerm::Constant ? condition.constantA : condition.constantB;
	int64_t constantExpressionTerm = operation.termA == InstructionTerm::Constant ? operation.constantA : operation.constantB;

	if (condition.conditionType == ConditionTypes::Less)
	{
		int64_t start = constantConditionTerm; // TODO: from this point forward

		if (operation.sign == OperationSign::Plus)
		{
			// a - 4 if a < 5
            // -4     -3     -2     -1      0      1       2       3       4       5       6        7       8       9       10
			// (1, 0) (1, 0) (1, 0) (1, 0) (1, 0) (0, 0)  (0, 0)  (0, 0)  (0, 0)  (0, 1)  (0, 1)   (0, 1)  (0, 1)  (0, 1)  (0, 1)
			result.emplace_back(-INF, start + min(constantExpressionTerm, 0ll) - 1, true);
			if (constantConditionTerm > 0)
			{
				result.emplace_back(start, start + constantExpressionTerm - 1, true);
				result.emplace_back(start, start + constantExpressionTerm - 1, false);
			}
			result.emplace_back(start + max(constantExpressionTerm, 0ll), INF, false);

			return;
			
		}
		if (operation.sign == OperationSign::Minus)
		{
			// 3 - a if a < 5
			// -5     -4     -3     -2     -1      0      1      2      3      4      5       6        7       8       9       10
			// (0, 0) (0, 0) (0, 0) (0, 0) (1, 0) (1, 0) (1, 0) (1, 0) (1, 0) (1, 0) (1, 0)...
			if (constantExpressionTerm > 0)
			{
				result.emplace_back(constantConditionTerm - start + 1, INF, true);
			}

			// -10 - a if a < 5
			// -5     -4     -3     -2     -1      0      1      2      3      4      5       6      7      8       9       10
			// (1, 0) (1, 0) (1, 0) (1, 0) (1, 0) (1, 0) (1, 0) (1, 0) (1, 0) (1, 0) (1, 1)  (1, 1) (1, 1) (1, 1)... 

			// TODO: Greist... bag pl
			if (constantExpressionTerm < 0)
			{
				multiplier = 0;
				result.emplace_back(start, INF, false);
				result.emplace_back(start, INF, true);

			}
			// TODO: what happens at 0?

			return;
		}

	}
	if (condition.conditionType == ConditionTypes::Greater)
	{
		int64_t start = constantConditionTerm;
		if (operation.sign == OperationSign::Plus)
		{
			if (constantExpressionTerm > 0)
			{
				multiplier = 0;
				resultSpecialBranchingInterval = make_pair(start + 1, start + constantConditionTerm);
				return true;
			}

			if (constantExpressionTerm < 0)
			{
				multiplier = 2;
				resultSpecialBranchingInterval = make_pair(start + constantConditionTerm + 1 , start);
				return true;
			}
		}
		else
		{
			if (constantExpressionTerm > 0)
			{
				/// 3 - a if a > 5
				/// 1 2 3 4 5 6 7 8 9 10
				/// 1 1 1 1 0 0 0 0 0 0 

				multiplier = 0;
				resultSpecialBranchingInterval = make_pair(start, INF);
				return true;
			}
			if (constantExpressionTerm < 0)
			{
				// -3 - x if x > 5
				// -11 -10 -9 -8 -7 -6 -5 -4 -3 -2 -1 0 1 2 3 4 5 6 7 8 9
				//   2  2   2  1  1  1  1  1  1  1  1 1 1 1 1 1 1 1 1 1 1

				multiplier = 2;
				resultSpecialBranchingInterval = make_pair(-INF, constantConditionTerm - start - 1);
				return true;
			}
		}
	}

	multiplier = 1;
	return false;
}

int main()
{
	vector<Instruction> instructions;

	ifstream fin("input.txt");
	string instructionLine;
	while (getline(fin, instructionLine))
	{
		stringstream currentLineStream;
		currentLineStream << instructionLine;

		string acc, equals;
		currentLineStream >> acc >> equals;
		string term1, sign, term2;
		currentLineStream >> term1 >> sign >> term2;

		OperationDescription opDesc;

		try
		{
			opDesc.constantA = stoll(term1);
			opDesc.termA = InstructionTerm::Constant;
		}
		catch (const invalid_argument&)
		{
			opDesc.termA = InstructionTerm::Accumulator;
		}

		try
		{
			opDesc.constantB = stoll(term2);
			opDesc.termB = InstructionTerm::Constant;
		}
		catch (const invalid_argument&)
		{
			opDesc.termB = InstructionTerm::Accumulator;
		}

		if (sign == "+")
			opDesc.sign = OperationSign::Plus;
		if (sign == "-")
			opDesc.sign = OperationSign::Minus;

		Instruction currentInstruction;
		currentInstruction.operation = opDesc;

		string ifStatement;
		if (currentLineStream >> ifStatement && ifStatement == "if")
		{
			ConditionDescription condDesc;
			string cmp1, cmpOp, cmp2;
			currentLineStream >> cmp1 >> cmpOp >> cmp2;

			try
			{
				condDesc.constantA = stoll(cmp1);
				condDesc.termA = InstructionTerm::Constant;
			}
			catch (const invalid_argument&)
			{
				condDesc.termA = InstructionTerm::Accumulator;
			}

			try
			{
				condDesc.constantB = stoll(cmp2);
				condDesc.termB = InstructionTerm::Constant;
			}
			catch (const invalid_argument&)
			{
				condDesc.termB = InstructionTerm::Accumulator;
			}

			if (cmpOp == "<")
				condDesc.conditionType = ConditionTypes::Less;
			if (cmpOp == ">")
				condDesc.conditionType = ConditionTypes::Greater;

			currentInstruction.condition = condDesc;
		}

		instructions.push_back(currentInstruction);
	}
	fin.close();

	int64_t accumulator = 2026;
	for (const auto& instruction : instructions)
		instruction.Execute(accumulator);

	cout << accumulator << '\n';

	//unordered_set<int64_t> outputs;
	//outputs.insert(2026);
	//for (int instructionIndex = instructions.size() - 1; instructionIndex >= 0; instructionIndex--)
	//{
	//	unordered_set<int64_t> newOutputs;
	//	for (auto& output : outputs)
	//	{
	//		int64_t input1, input2;
	//		auto inputsCount = instructions[instructionIndex].GetInputsForOutput(output, input1, input2);
	//		if (inputsCount >= 1)
	//			newOutputs.insert(input1);
	//		if (inputsCount >= 2)
	//			newOutputs.insert(input2);

	//	}
	//	outputs = newOutputs;
	//}
	//cout << outputs.size() << "\n";
	
	vector<IntervalForOutput> currentIntervals;
	currentIntervals.emplace_back(MINUS_INF, 2025, 0);
	currentIntervals.emplace_back(2026, 2026, 1);
	currentIntervals.emplace_back(2027, INF, 0);

	for (int instructionIndex = instructions.size() - 1; instructionIndex >= 0; instructionIndex--)
		instructions[instructionIndex].GetPreviousIntervals(currentIntervals);

	return 0;
}