#include "InstructionNode.h"

InstructionNode::InstructionNode(int priority, std::string original, std::string type)
{
	this->next = nullptr;;
	this->priority = priority;
	this->original = original;
	this->type = type;
}
void InstructionNode::setNext(InstructionNode* next)
{
	this->next = next;
}
InstructionNode* InstructionNode::getNext()
{
	return next;
}

void InstructionNode::setPriority(int priority)
{
	this->priority = priority;
}

int InstructionNode::getPriority()
{
	return priority;
}

std::string InstructionNode::getOriginal()
{
	return original;
}

std::string InstructionNode::getType()
{
	return this->type;
}
