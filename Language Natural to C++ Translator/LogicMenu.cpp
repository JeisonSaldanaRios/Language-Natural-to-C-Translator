#include "LogicMenu.h"
LogicMenu::LogicMenu(wstring instructions)
{
	this->fail = NULL;
	this->instructions = instructions;
	operation[0] = new OperatorList("operation");
	operation[1] = new OperatorList("structure");
	operation[2] = new OperatorList("auxiliar");
	operation[3] = new OperatorList("condition");
	operation[4] = new OperatorList("operation");
	
}

bool LogicMenu::searchValues()
{
	std::wstringstream ss(instructions);
	std::wstring word;

	while (ss >> word)
	{
		std::string value(word.begin(), word.end());
		if (value.empty()) return false;

		if (operation[0]->isNumber(value)) continue;

		bool found = false;
		for (int i = 0; i < 5; i++)
		{
			if (operation[i]->existValue(value))
			{
				found = true;
				break;
			}
		}

		if (!found) return false;
	}

	return true;
}


int LogicMenu::ValueNotFound()
{
	return fail;
}














bool LogicMenu::findByText(string text, string value)
{
	istringstream stream(text);
	string line;
	int numLine = 1;
	while (getline(stream, line)) {
		if (line.find(value) == std::string::npos) {
			return false;
		}
		numLine++;
	}
	return true;
}