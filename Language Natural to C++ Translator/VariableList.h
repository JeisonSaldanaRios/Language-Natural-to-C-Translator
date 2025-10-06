#pragma once
#include "Node.h"
class VariableList
{
private:
	Node* head;
public:
	VariableList();
	void add(std::string node);
	void add(std::string value, bool isStructure);
	bool searchValue(std::string value);
	void resumeCode();
	void searchShortCode(Node* node);
	void resumeStructure();
	std::string insertInStructure(std::string structure, std::string code);
	std::string getCodeText();
	std::string putInsideMain();
	void makeIndentation(std::string& mainFunctionCode, std::istringstream& ss, std::string& line, int& indentLevel);
	bool isFunction(Node* node);
	Node* getMainFunctionNode();
	std::string getCode();
};