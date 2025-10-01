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
	VariableList variables;
	string results;
	string resultsByString;
	string conditions; //pilaaaa

public:
	LogicMenu(wstring instructions);
	bool isValidText();
	bool searchByLine(wstring line, int count);
	void setOperations(string value, int order);
	void setValues(string value, int order);
	int searchCategory(string value);
	bool InOrderStructure(int &order, string value);
	bool inOrderOperation(int order, string value);
	bool isCreateVariable(int order, string value);
	string createVariable(string value);
	wstring getResultsFile();
	bool inOrderWords(string value, int order);
	bool isCondition(string value, int order);
	int ValueNotFound();

	bool findByText(string text, string value);

};