#include <iostream>
#include "InstructionNode.h"
class InstructionList
{
private:
	InstructionNode* head;

public:
	InstructionList();
	InstructionNode* getHead();
	void add(int priority, std::string original, std::string type);
	void sortByPriority();

};

