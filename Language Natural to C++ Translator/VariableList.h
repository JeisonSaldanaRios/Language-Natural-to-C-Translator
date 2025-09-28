#pragma once
#include "Node.h"
class VariableList
{
private:
	Node* head;
public:
	VariableList();
	void add(std::string node);
	bool searchValue(std::string value);
	bool isValidValue(std::string value);
	bool ValidateInstruction(std::wstring& content);
	void generateDefaultValues();
};