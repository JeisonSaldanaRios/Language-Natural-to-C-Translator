#include "LogicMenu.h"
LogicMenu::LogicMenu(wstring instructions)
{
	this->fail = NULL;
	this->instructions = instructions;
	operation = OperatorList();
	structure = StructureList();
	variable = VariableList();
}

bool LogicMenu::searchValues()
{
	if (operation.ValidateInstruction(instructions) || structure.ValidateInstruction(instructions) || variable.ValidateInstruction(instructions))
	{
		return true;
	}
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