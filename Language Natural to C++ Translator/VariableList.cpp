#include "VariableList.h"

#include <sstream>

VariableList::VariableList()
{
	this->head = nullptr;

}
void VariableList::add(std::string value)
{
	Node* newNode = new Node();
	newNode->setValue(value);
	newNode->setNext(nullptr);
	if (head == nullptr)
	{
		head = newNode;
	}
	else
	{
		Node* assistant = head;
		while (assistant->getNext() != nullptr)
		{
			assistant = assistant->getNext();
		}
		assistant->setNext(newNode);
	}
}
bool VariableList::searchValue(std::string value)
{
	if (!head) return false;
	Node* newNode = head;
	while (!newNode)
	{
		if (newNode->getValue() == value) return true;
		newNode = newNode->getNext();
	}
	return false;
}
