#pragma once
#include "Node.h"
class StructureList
{
private:
	Node* head;
public:
	StructureList();
	void add(std::string value);
	bool searchValue(std::string value);
	bool isValidValue(std::string value);
	bool ValidateInstruction(std::wstring& content);
	void generateDefaultValues();
};