#include "Node.h"

Node::Node() 
{
	this->next = nullptr;
	this->value = "";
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