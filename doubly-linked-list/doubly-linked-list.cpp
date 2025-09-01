#include <iostream>
using namespace std;
//okay, code missing the the reference delete and insert at position functions, and my functions need to be fixed

class Node {
public:
	int data;
	Node* next;
	Node* prev;
	Node(int item) {
		data = item;
		next = NULL;
		prev = NULL;
	}
};

class DoublyLinkedList {
public:
	Node* head;
	DoublyLinkedList() {
		head = NULL;
	}

	void append(int value) {
		Node* newNode = new Node(value);
		if (head == NULL) //case list is empty
			head = newNode;
		else {
			Node* temp = head;
			while (temp->next != NULL) {
				temp = temp->next;
			}
			temp->next = newNode;
			newNode->prev = temp;
			//delete temp;  //should we always do this?
		}
	}

	void insertFirst(int data) {
		Node* newNode = new Node(data);
		newNode->next = head;
		head = newNode;
	}

	void printForward() {
		Node* temp = head;
		while (temp != NULL) {
			cout << temp->data << " ";
			temp = temp->next;
		}
		cout << endl;
	}

	void printBackward() {
		Node* temp = head;
		while (temp->next != NULL)
			temp = temp->next;
		while (temp != NULL) {
			cout << temp->data << " ";
			temp = temp->prev;
		}
		cout << endl;
	}

	//well, regarding the count and insertBefore methods, need to get checked
	int Count() {
		int counter = 0;
		Node* temp = head;
		while (head != NULL) {
			counter++;
			temp = temp->next;
		}
		return counter;
	}

	void insertBefore(int pos, int value) {
		if (head == NULL) {
			insertFirst(value);
			return;
		}

		if (pos > Count()) {
			cout << "Position does not exist\n";
			return;
		}

		Node* temp = head;
		int i = 0;
		while (i != pos - 1) {
			temp = temp->next;
			i++;
		}

		Node* newNode = new Node(value);
		newNode->next = temp->next;
		newNode->prev = temp;
		temp->next->prev = newNode;
		temp->next = newNode;
	}

	int isFound(int item) {
		Node* temp = head;
		while (temp != NULL) {
			if (temp->data == item)
				return 1;
			temp = temp->next;
		}
		return 0;
	}



	void Delete(int item) {
		//little check before getting into cases
		if (!isFound(item))
			return;

		Node* temp = head;

		//case 1: its the first and only node
		if (temp->data == item && temp->next == NULL) {
			head = NULL;
			delete temp;
			return;
		}
		//case 2: its the first node but there is node after it
		else if (temp->data == item && temp->next != NULL) {
			head = temp->next;
			temp->next->prev = NULL;
			delete temp;
			return;
		}

		//this while handles the two other case whether its mid or last node
		while (temp->data != item) {
			temp = temp->next;
		}

		//case 3: node is in the middle
		if (temp->next != NULL) {
			temp->prev->next = temp->next;
			temp->next->prev = temp->prev;
			delete temp;
			return;
		}
		//case 4: node is last
		else {
			temp->prev->next = NULL;
			delete temp;
			return;
		}
	}
	////////////////////////////////////////////////////////////////
	void insertAtPosition(int pos, int data) {
		Node* newNode = new Node(data);
		if (pos == 0){  //insert at head
			newNode->next = head;
		if (head != NULL)
			head->prev = newNode;
		head = newNode;
		return;
	}

		


};


int main(){
	DoublyLinkedList list;
	
	list.append(1);
	list.append(2);
	list.append(3);
	list.printForward();
	list.printBackward();
	list.Delete(2);
	list.printForward();
	list.insertBefore(1, 1);
	list.printForward();
}

