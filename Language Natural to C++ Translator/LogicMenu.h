#pragma once
#include "VariableList.h"
#include "OperatorList.h"
#include <sstream>
#include <string>
#include <iostream>
#include "Stack.h"
#include "InstructionList.h"
using namespace std;
class LogicMenu
{
private:
	int fail;
	wstring instructions;
	OperatorList* operation[7];
	string results;
	string resultsByString;
	string assistantResults;
	Stack conditions;
	VariableList variables;
	VariableList codeGenerated;
	InstructionList instruction;
	int sizeInput;
	int quantityInput;

public:
	LogicMenu(wstring instructions);
	int getSizeInputText(wstring instruction);
	void parseInstructions();
	int getPriority(string type);
	string getType(string palabra);
	bool isValidText();
	bool searchByLine(InstructionNode* actualLine, int count);
	void setOperations(string value, int order, bool isInside);
	void setValues(string value, int order);
	int searchCategory(string value);
	bool InOrderStructure(int &order, string value);
	bool inOrderOperation(int order, string value);
	bool isShowDataEnd(int& order, string value, bool isInside);
	bool setExecutionCommands(int order, string value, bool isFunction, bool isCall);
	void createFunction(int order, string value);
	bool isCreateVariable(int order, string value);
	string createVariable(string value);
	wstring getResultsFile();
	bool inOrderWords(string value, int order);
	void setCondition();

};