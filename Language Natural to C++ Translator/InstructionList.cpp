#include "InstructionList.h"

InstructionList::InstructionList()
{
	this->head = nullptr;
}
InstructionNode* InstructionList::getHead()
{
	return this->head;
}
void InstructionList::add(int priority, std::string original, std::string type)
{
	InstructionNode* newNode = new InstructionNode(priority, original, type);
	if (head == nullptr) 
	{
		head = newNode;
	}
	else
	{
		InstructionNode* assistant = head;
		while (assistant->getNext() != nullptr)
		{
			assistant = assistant->getNext();
		}
		assistant->setNext(newNode);
	}
}
void InstructionList::sortByPriority() {
	if (!head) return;
	bool swapped = true;
	while (swapped) {
		swapped = false;
		InstructionNode* current = head;
		while (current->getNext()) {
			if (current->getPriority() > current->getNext()->getPriority()) {
				int temp = current->getPriority();
				current->setPriority(current->getNext()->getPriority());
				current->getNext()->setPriority(temp);
				swapped = true;
			}
			current = current->getNext();
		}
	}
}

