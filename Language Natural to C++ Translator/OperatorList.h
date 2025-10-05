#pragma once
#include "Node.h"
class OperatorList {
private:
	Node* head;

public:
	OperatorList(std::string data);
	OperatorList();
	void add(std::string node);
	bool existValue(std::string value);
	bool validateInstruction(std::wstring& content);
	bool isNumber(std::string number);
	bool isWord(std::string number);
	std::string getValues(std::string value);
	void generateDefaultValues(std::string data);
};