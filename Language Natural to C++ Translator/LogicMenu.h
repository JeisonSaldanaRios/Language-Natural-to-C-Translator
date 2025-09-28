#pragma once
#include "StructureList.h"
#include "VariableList.h"
#include "OperatorList.h"
#include <sstream>
#include <string>
#include <iostream>
using namespace std;
class LogicMenu
{
private:
	int fail;
	wstring instructions;
	OperatorList* operation[5];

public:
	LogicMenu(wstring instructions);
	bool searchValues();
	int ValueNotFound();

	bool findByText(string text, string value);

};