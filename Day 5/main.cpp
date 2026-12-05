#include <iostream>
#include <fstream>

#include <string>
#include <vector>
#include <queue>

#include <unordered_set>

using namespace std;

typedef unsigned long long MicrowaveNumber;

constexpr static int    MAX_DISPLAY_DIGITS     = 4;

const     static string BUTTON_START_STRING    = "[";
const     static string BUTTON_END_STRING      = "]";
const     static string CONVERT_NUMBER_STRING  = "->";
const     static string MULTIPLY_NUMBER_STRING = "*";
const     static string DIVIDE_NUMBER_STRING   = "/";
const     static string BASE_8_STRING          = "oct";
const     static string BACKSPACE_STRING       = "bksp";

struct IMicrowaveButton
{
	virtual ~IMicrowaveButton() = default;

	MicrowaveNumber Execute(MicrowaveNumber);

protected:

	static  MicrowaveNumber FromReverseOrderDigits(const vector<uint8_t>&);
	virtual MicrowaveNumber OnExecute(MicrowaveNumber) = 0;
	
};

struct AppendButton : IMicrowaveButton
{
	MicrowaveNumber a;

	explicit AppendButton(MicrowaveNumber);

	MicrowaveNumber OnExecute(MicrowaveNumber) override;
};

struct MultiplyButton : IMicrowaveButton
{
	MicrowaveNumber a;

	explicit MultiplyButton(MicrowaveNumber);

	MicrowaveNumber OnExecute(MicrowaveNumber) override;
};

struct DivideButton : IMicrowaveButton
{
	MicrowaveNumber a;
	
	explicit DivideButton(MicrowaveNumber);

	MicrowaveNumber OnExecute(MicrowaveNumber) override;
};

struct ReplaceButton : IMicrowaveButton
{
	MicrowaveNumber a;
	MicrowaveNumber b;

	explicit ReplaceButton(MicrowaveNumber, MicrowaveNumber);

	MicrowaveNumber OnExecute(MicrowaveNumber) override;
};

struct OctButton : IMicrowaveButton
{
	MicrowaveNumber OnExecute(MicrowaveNumber) override;
};

struct BackspaceButton : IMicrowaveButton
{
	MicrowaveNumber OnExecute(MicrowaveNumber) override;
};


MicrowaveNumber IMicrowaveButton::Execute(const MicrowaveNumber currentNumber)
{
	MicrowaveNumber output = OnExecute(currentNumber);
	return output < static_cast<MicrowaveNumber>(pow(10, MAX_DISPLAY_DIGITS)) ? output : currentNumber;
}

MicrowaveNumber IMicrowaveButton::FromReverseOrderDigits(const vector<uint8_t>& digits)
{
	MicrowaveNumber newNumber = 0;
	for (int i = static_cast<int>(digits.size()) - 1; i >= 0; i--)
		newNumber = newNumber * 10 + digits[i];
	return newNumber;
}


AppendButton::AppendButton(const MicrowaveNumber a) :
	a(a)
{
}

MicrowaveNumber AppendButton::OnExecute(const MicrowaveNumber currentNumber)
{
	return currentNumber * 10 + a;
}

MultiplyButton::MultiplyButton(const MicrowaveNumber a) :
	a(a)
{
}

MicrowaveNumber MultiplyButton::OnExecute(const MicrowaveNumber currentNumber)
{
	return currentNumber * a;
}

DivideButton::DivideButton(const MicrowaveNumber a) :
	a(a)
{
}

MicrowaveNumber DivideButton::OnExecute(const MicrowaveNumber currentNumber)
{
	return currentNumber / a;
}

ReplaceButton::ReplaceButton(const MicrowaveNumber a, const MicrowaveNumber b) :
	a(a),
	b(b)
{
}

MicrowaveNumber ReplaceButton::OnExecute(const MicrowaveNumber currentNumber)
{
	MicrowaveNumber oldNumber = currentNumber;
	
	vector<uint8_t> digits;

	if (oldNumber == 0 && a == 0)
		return b;

	while (oldNumber != 0)
	{
		auto lastDigit = oldNumber % 10;
		if (lastDigit == a)
			lastDigit = b;

		digits.push_back(static_cast<uint8_t>(lastDigit));
		oldNumber /= 10;
	}

	return FromReverseOrderDigits(digits);
}

MicrowaveNumber OctButton::OnExecute(const MicrowaveNumber currentNumber)
{
	MicrowaveNumber oldNumber = currentNumber;

	vector<uint8_t> digits;
	while (oldNumber != 0)
	{
		const auto newDigit = oldNumber % 8;
		digits.push_back(static_cast<uint8_t>(newDigit));
		oldNumber /= 8;
	}

	return FromReverseOrderDigits(digits);
}


MicrowaveNumber BackspaceButton::OnExecute(const MicrowaveNumber currentNumber)
{
	return currentNumber / 10;
}

namespace
{
	void ReadInput(vector<IMicrowaveButton*>& microwaveButtons)
	{
		ifstream fin("input.txt");
		string buttonString;

		while (fin >> buttonString)
		{
			string buttonContent = buttonString;
			if (buttonContent.size() < 2)
				continue;

			if (buttonContent.find(BUTTON_START_STRING) != string::npos)
				buttonContent.erase(buttonContent.find(BUTTON_START_STRING), BUTTON_START_STRING.size());

			if (buttonContent.find(BUTTON_END_STRING) != string::npos)
				buttonContent.erase(buttonContent.find(BUTTON_END_STRING), BUTTON_END_STRING.size());

			try
			{
				MicrowaveNumber a = stoi(buttonContent);

				string aString = to_string(a);
				string remainingContent = buttonContent;
				remainingContent.erase(remainingContent.find(aString), aString.size());
				if (remainingContent.find(CONVERT_NUMBER_STRING) != string::npos)
					remainingContent.erase(remainingContent.find(CONVERT_NUMBER_STRING), CONVERT_NUMBER_STRING.size());

				try
				{
					MicrowaveNumber b = stoi(remainingContent);
					microwaveButtons.push_back(new ReplaceButton(a, b));
				}
				catch (const invalid_argument&)
				{
					microwaveButtons.push_back(new AppendButton(a));
				}

			}
			catch (const invalid_argument&)
			{
				string mathOps[] = {MULTIPLY_NUMBER_STRING, DIVIDE_NUMBER_STRING};

				for (auto mathOpIndex = 0; mathOpIndex < 2; mathOpIndex++)
				{
					string mathOp = mathOps[mathOpIndex];
					if (buttonContent.find(mathOp) != string::npos)
					{
						string remainingContent = buttonContent.erase(buttonContent.find(mathOp), mathOp.size());
						try
						{
							MicrowaveNumber a = stoi(remainingContent);

							if (mathOpIndex == 0)
								microwaveButtons.push_back(new MultiplyButton(a));
							if (mathOpIndex == 1)
								microwaveButtons.push_back(new DivideButton(a));
						}
						catch (const invalid_argument&)
						{
						}
					}
				}

				if (buttonContent == BASE_8_STRING)
					microwaveButtons.push_back(new OctButton());

				if (buttonContent == BACKSPACE_STRING)
					microwaveButtons.push_back(new BackspaceButton());
			}

		}
		fin.close();
	}

	MicrowaveNumber Solve1(const vector<IMicrowaveButton*>& microwaveButtons)
	{
		unordered_set<MicrowaveNumber> occuredNumbers;

		for (auto i = 0; cmp_less(i, microwaveButtons.size()); i++)
		{
			MicrowaveNumber firstButtonNumber = microwaveButtons[i]->Execute(0);
			if (!occuredNumbers.contains(firstButtonNumber))
				occuredNumbers.insert(firstButtonNumber);
			for (auto j = 0; cmp_less(j, microwaveButtons.size()); j++)
			{
				MicrowaveNumber secondButtonNumber = microwaveButtons[j]->Execute(firstButtonNumber);
				if (!occuredNumbers.contains(secondButtonNumber))
					occuredNumbers.insert(secondButtonNumber);
				for (auto k = 0; cmp_less(k, microwaveButtons.size()); k++)
					if (MicrowaveNumber thirdButtonNumber = microwaveButtons[k]->Execute(secondButtonNumber); 
						!occuredNumbers.contains(thirdButtonNumber))
						occuredNumbers.insert(thirdButtonNumber);
			}
		}

		MicrowaveNumber answer = 0;
		for (auto& microwaveNumber : occuredNumbers)
			answer += microwaveNumber;

		return answer;
	}

	MicrowaveNumber Solve2(const vector<IMicrowaveButton*>& microwaveButtons)
	{
		unordered_set<MicrowaveNumber> occuredNumbers;

		queue<MicrowaveNumber> toExplore;
		toExplore.push(0);
		occuredNumbers.insert(0);

		while (!toExplore.empty())
		{
			MicrowaveNumber currentNumber = toExplore.front();
			toExplore.pop();

			for (const auto microwaveButton : microwaveButtons)
			{
				if (const auto nextNumber = microwaveButton->Execute(currentNumber); 
					!occuredNumbers.contains(nextNumber))
				{
					toExplore.push(nextNumber);
					occuredNumbers.insert(nextNumber);
				}
			}
		}

		MicrowaveNumber answer = 0;
		for (auto& microwaveNumber : occuredNumbers)
			answer += microwaveNumber;

		return answer;
	}

	void ClearButtons(vector<IMicrowaveButton*>& microwaveButtons)
	{
		for (auto& microwaveButton : microwaveButtons)
		{
			delete microwaveButton;
			microwaveButton = nullptr;
		}
		microwaveButtons.clear();
	}
}

int main()
{
	vector<IMicrowaveButton*> microwaveButtons;
	
	ReadInput(microwaveButtons);
	
	cout << Solve1(microwaveButtons) << '\n';
	cout << Solve2(microwaveButtons) << '\n';

	ClearButtons(microwaveButtons);

	return 0;
}
