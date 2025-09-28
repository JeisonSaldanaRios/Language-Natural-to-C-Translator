#pragma once
#include "Node.h"
class OperatorList {
private:
	Node* head;

public:
	OperatorList();
	void add(std::string node);
	bool searchValue(std::string value);
	bool isValidValue(std::string value);
	bool ValidateInstruction(std::wstring& content);
	void generateDefaultValues();
};