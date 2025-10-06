#pragma once
#include <iostream>
class Node {
private:
	Node* next;
	std::string value;
	bool isStructure;

public:
	Node();
	void setNext(Node* next);
	void setValue(std::string value);
	Node* getNext();
	std::string getValue();
	void setIsStructure(bool isStructure);
	bool getIsStructure();

};