#include <iostream>
#include <fstream>

#include <string>
#include <vector>
#include <queue>

#include <unordered_set>

using namespace std;

typedef unsigned long long MicrowaveNumber;

struct IMicrowaveButton
{
	virtual ~IMicrowaveButton() = default;

	MicrowaveNumber Execute(MicrowaveNumber);

protected:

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
	if (output < 10000)
		return output;

	return currentNumber;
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
	MicrowaveNumber newNumber = 0;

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

	for (int i = static_cast<int>(digits.size()) - 1; i >= 0; i--)
		newNumber = newNumber * 10 + digits[i];

	return newNumber;
}

MicrowaveNumber OctButton::OnExecute(const MicrowaveNumber currentNumber)
{
	MicrowaveNumber oldNumber = currentNumber;
	MicrowaveNumber newNumber = 0;

	vector<uint8_t> digits;
	while (oldNumber != 0)
	{
		auto newDigit = oldNumber % 8;
		digits.push_back(static_cast<uint8_t>(newDigit));
		oldNumber /= 8;
	}

	// TODO: Copy pasta from above
	for (int i = static_cast<int>(digits.size()) - 1; i >= 0; i--)
		newNumber = newNumber * 10 + digits[i];

	return newNumber;
}


MicrowaveNumber BackspaceButton::OnExecute(const MicrowaveNumber currentNumber)
{
	return currentNumber / 10;
}

MicrowaveNumber Solve1(const vector<IMicrowaveButton*>& microwaveButtons)
{
	unordered_set<MicrowaveNumber> occuredNumbers;

	for (int i = 0; i < microwaveButtons.size(); i++)
	{
		MicrowaveNumber firstButtonNumber = microwaveButtons[i]->Execute(0);
		if (!occuredNumbers.contains(firstButtonNumber))
			occuredNumbers.insert(firstButtonNumber);
		for (int j = 0; j < microwaveButtons.size(); j++)
		{
			MicrowaveNumber secondButtonNumber = microwaveButtons[j]->Execute(firstButtonNumber);
			if (!occuredNumbers.contains(secondButtonNumber))
				occuredNumbers.insert(secondButtonNumber);
			for (int k = 0; k < microwaveButtons.size(); k++)
			{
				MicrowaveNumber thirdButtonNumber = microwaveButtons[k]->Execute(secondButtonNumber);
				if (!occuredNumbers.contains(thirdButtonNumber))
					occuredNumbers.insert(thirdButtonNumber);
			}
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

		for (auto microwaveButton : microwaveButtons)
		{
			const auto nextNumber = microwaveButton->Execute(currentNumber);
			if (!occuredNumbers.contains(nextNumber))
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

int main()
{
	ifstream fin("input.txt");
	string buttonString;
	vector<IMicrowaveButton*> microwaveButtons;

	while (fin >> buttonString)
	{
		string buttonContent = buttonString;
		if (buttonContent.size() < 2)
			continue;

		if (buttonContent.find('[') != string::npos)
			buttonContent.erase(buttonContent.find('['), 1);

		if (buttonContent.find(']') != string::npos)
			buttonContent.erase(buttonContent.find(']'), 1);
		
		//cout << buttonContent << '\n';

		try
		{
			MicrowaveNumber a = stoi(buttonContent);

			string aString = to_string(a);
			string remainingContent = buttonContent;
			remainingContent.erase(remainingContent.find(aString), aString.size());
			if (remainingContent.find("->") != string::npos)
				remainingContent.erase(remainingContent.find("->"), 2);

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
			if (buttonContent.find('*') != string::npos)
			{
				string remainingContent = buttonContent.erase(buttonContent.find('*'), 1);
				try
				{
					MicrowaveNumber a = stoi(remainingContent);
					microwaveButtons.push_back(new MultiplyButton(a));
				}
				catch (const invalid_argument&)
				{
				}
			}
			// TODO: Bleah copy pasta divide
			if (buttonContent.find('/') != string::npos)
			{
				string remainingContent = buttonContent.erase(buttonContent.find('/'), 1);
				try
				{
					MicrowaveNumber a = stoi(remainingContent);
					microwaveButtons.push_back(new DivideButton(a));
				}
				catch (const invalid_argument&)
				{
				}
			}

			if (buttonContent == "oct")
				microwaveButtons.push_back(new OctButton());

			if (buttonContent == "bksp")
				microwaveButtons.push_back(new BackspaceButton());
		}

	}
	fin.close();
	
	cout << Solve1(microwaveButtons) << '\n';
	cout << Solve2(microwaveButtons) << '\n';

	for (auto& microwaveButton : microwaveButtons)
	{
		delete microwaveButton;
		microwaveButton = nullptr;
	}
	microwaveButtons.clear();

	return 0;
}
