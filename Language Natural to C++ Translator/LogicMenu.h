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
	wstring results;
	string variables;

public:
	LogicMenu(wstring instructions);
	bool isValidText();
	bool searchByLine(wstring line);
	int searchCategory(string value);
	bool inOrderOperation(int order, string value, bool isNumber);
	bool isCreateVariable(int order, string value);
	string createVariable(string value);
	wstring getResultsFile();
	bool inOrderWords(string value, int order);
	int ValueNotFound();

	bool findByText(string text, string value);

};