#include "VariableList.h"

#include <sstream>

VariableList::VariableList()
{
	this->head = nullptr;
	generateDefaultValues();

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
bool VariableList::isValidValue(std::string value)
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

bool VariableList::ValidateInstruction(std::wstring& content)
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
void VariableList::generateDefaultValues()
{
	add("sumar");
	add("restar");
	add("multiplicar");
	add("dividir");
	add("resultado");
	add("y");
}