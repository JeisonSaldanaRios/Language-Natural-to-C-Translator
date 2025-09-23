#pragma once
#include "Node.h"
class List {
private:
	Node* head;

public:
	List();
	void add(std::string node);
	bool isValidValue(std::string value);
	bool ValidateInstruction(std::wstring& content);
	void generateDefaultValues();
};