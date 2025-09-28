#include "OperatorList.h"
#include <sstream>

OperatorList::OperatorList()
{
	this->head = nullptr;
	generateDefaultValues();

}

void OperatorList::add(std::string value)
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
bool OperatorList::searchValue(std::string value)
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
bool OperatorList::isValidValue(std::string value)
{
	if (head->getValue() == value)
	{
		return true;
	}
	Node* assistant = head;
	while (assistant != nullptr)
	{
		if (assistant->getValue() == value) return true;
		assistant = assistant->getNext();
	}
	return false;
}

bool OperatorList::ValidateInstruction(std::wstring& content)
{
	std::wstringstream ss(content);
	std::wstring word;

	while (ss >> word)
	{
		std::string value(word.begin(), word.end());

		if (!value.empty() && value[0] >= '0' && value[0] <= '9')
		{
			continue;
		}
		if (!isValidValue(value))
		{
			return false;
		}
	}
	return true;
}
void OperatorList::generateDefaultValues()
{
	add("sumar");
	add("restar");
	add("multiplicar");
	add("dividir");
	add("resultado");
	add("y");
	add("o");
	add("condición");
	add("igual a");
	add("diferente de");
	add("mayor que");
	add("menor que");

}