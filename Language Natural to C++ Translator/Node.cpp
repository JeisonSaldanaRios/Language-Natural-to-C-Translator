#include "Node.h"

Node::Node() 
{
	this->next = nullptr;
	this->value = "";
	this->isStructure = false;
}
void Node::setNext(Node* next) 
{
	this->next = next;
}
void Node::setValue(std::string value)
{
	this->value = value;
}
Node* Node::getNext()
{
	return next;
}
std::string Node::getValue()
{
	return value;
}
void Node::setIsStructure(bool isStructure)
{
	this->isStructure = isStructure;
}
bool Node::getIsStructure()
{
	return isStructure;
}