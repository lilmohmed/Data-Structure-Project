#include <iostream>
#include <string>
using namespace std;

const int MAX = 100;

// ==================== BST: REPAIR TICKETS ====================

struct TicketNode
{
    int ticketID;
    string customerName;
    string phone;
    string eyewearType;
    string problem;
    string status;

    TicketNode* left;
    TicketNode* right;
};

TicketNode* root = NULL;
int nextTicketID = 1001;

TicketNode* createTicket(int id)
{
    TicketNode* newNode = new TicketNode;

    newNode->ticketID = id;
    newNode->customerName = "";
    newNode->phone = "";
    newNode->eyewearType = "";
    newNode->problem = "";
    newNode->status = "Waiting";

    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

TicketNode* insertTicket(TicketNode* node, int id)
{
    if (node == NULL)
        return createTicket(id);

    if (id < node->ticketID)
        node->left = insertTicket(node->left, id);
    else if (id > node->ticketID)
        node->right = insertTicket(node->right, id);

    return node;
}

TicketNode* searchTicket(TicketNode* node, int id)
{
    if (node == NULL || node->ticketID == id)
        return node;

    if (id < node->ticketID)
        return searchTicket(node->left, id);

    return searchTicket(node->right, id);
}

void displayTickets(TicketNode* node)
{
    if (node != NULL)
    {
        displayTickets(node->left);

        cout << "\nTicket ID: " << node->ticketID << endl;
        cout << "Customer: " << node->customerName << endl;
        cout << "Phone: " << node->phone << endl;
        cout << "Eyewear Type: " << node->eyewearType << endl;
        cout << "Problem: " << node->problem << endl;
        cout << "Status: " << node->status << endl;
        cout << "--------------------------\n";

        displayTickets(node->right);
    }
}

TicketNode* getSuccessor(TicketNode* node)
{
    TicketNode* current = node;

    while (current != NULL && current->left != NULL)
        current = current->left;

    return current;
}

TicketNode* deleteTicket(TicketNode* node, int id)
{
    if (node == NULL)
        return node;

    if (id < node->ticketID)
        node->left = deleteTicket(node->left, id);
    else if (id > node->ticketID)
        node->right = deleteTicket(node->right, id);
    else
    {
        if (node->left == NULL)
        {
            TicketNode* temp = node->right;
            delete node;
            return temp;
        }
        else if (node->right == NULL)
        {
            TicketNode* temp = node->left;
            delete node;
            return temp;
        }

        TicketNode* temp = getSuccessor(node->right);

        node->ticketID = temp->ticketID;
        node->customerName = temp->customerName;
        node->phone = temp->phone;
        node->eyewearType = temp->eyewearType;
        node->problem = temp->problem;
        node->status = temp->status;

        node->right = deleteTicket(node->right, temp->ticketID);
    }

    return node;
}

// ==================== QUEUE: WAITING REPAIRS ====================

int repairQueue[MAX];
int front = -1;
int rear = -1;

bool isQueueEmpty()
{
    return front == -1;
}

bool isQueueFull()
{
    return rear == MAX - 1;
}

void enqueue(int id)
{
    if (isQueueFull())
    {
        cout << "Queue is full!\n";
        return;
    }

    if (front == -1)
        front = 0;

    rear++;
    repairQueue[rear] = id;
}

int dequeue()
{
    if (isQueueEmpty())
        return -1;

    int id = repairQueue[front];

    if (front == rear)
    {
        front = -1;
        rear = -1;
    }
    else
        front++;

    return id;
}

int peekQueue()
{
    if (isQueueEmpty())
        return -1;

    return repairQueue[front];
}

int getRear()
{
    if (isQueueEmpty())
        return -1;

    return repairQueue[rear];
}

int queueSize()
{
    if (isQueueEmpty())
        return 0;

    return rear - front + 1;
}

void displayQueue()
{
    if (isQueueEmpty())
    {
        cout << "No waiting repairs.\n";
        return;
    }

    cout << "\nWaiting Repair IDs:\n";

    for (int i = front; i <= rear; i++)
        cout << repairQueue[i] << endl;
}

void removeFromQueue(int ticketID)
{
    if (isQueueEmpty())
        return;

    int count = 0;

    for (int i = front; i <= rear; i++)
    {
        if (repairQueue[i] != ticketID)
        {
            repairQueue[count] = repairQueue[i];
            count++;
        }
    }

    if (count == 0)
    {
        front = -1;
        rear = -1;
    }
    else
    {
        front = 0;
        rear = count - 1;
    }
}

// ==================== STACK: COMPLETED REPAIRS ====================

int completedStack[MAX];
int stackTop = -1;

bool isStackEmpty()
{
    return stackTop == -1;
}

bool isStackFull()
{
    return stackTop == MAX - 1;
}

void pushCompleted(int id)
{
    if (isStackFull())
    {
        cout << "Completed Stack is full!\n";
        return;
    }

    stackTop++;
    completedStack[stackTop] = id;

    cout << "Repair added to completed stack!\n";
}

int popCompleted()
{
    if (isStackEmpty())
        return -1;

    int id = completedStack[stackTop];
    stackTop--;

    return id;
}

int topCompleted()
{
    if (isStackEmpty())
        return -1;

    return completedStack[stackTop];
}

int stackSize()
{
    return stackTop + 1;
}

void displayStack()
{
    if (isStackEmpty())
    {
        cout << "No completed repairs yet.\n";
        return;
    }

    cout << "\nRecent Completed Repairs:\n";

    for (int i = stackTop; i >= 0; i--)
        cout << completedStack[i] << endl;
}

// ==================== LINKED LIST: REPAIR COMPONENTS ====================

struct ComponentNode
{
    int componentID;
    int ticketID;
    string componentName;
    int quantity;

    ComponentNode* next;
};

ComponentNode* head = NULL;
int nextComponentID = 1;

void insertComponent(int ticketID, string name, int quantity)
{
    ComponentNode* newNode = new ComponentNode;

    newNode->componentID = nextComponentID;
    newNode->ticketID = ticketID;
    newNode->componentName = name;
    newNode->quantity = quantity;
    newNode->next = NULL;

    if (head == NULL)
        head = newNode;
    else
    {
        ComponentNode* current = head;

        while (current->next != NULL)
            current = current->next;

        current->next = newNode;
    }

    nextComponentID++;

    cout << "Component added successfully!\n";
}

ComponentNode* searchComponent(int id)
{
    ComponentNode* current = head;

    while (current != NULL)
    {
        if (current->componentID == id)
            return current;

        current = current->next;
    }

    return NULL;
}

void deleteComponent(int id)
{
    if (head == NULL)
    {
        cout << "Component list is empty!\n";
        return;
    }

    if (head->componentID == id)
    {
        ComponentNode* temp = head;
        head = head->next;
        delete temp;

        cout << "Component deleted successfully!\n";
        return;
    }

    ComponentNode* current = head;

    while (current->next != NULL &&
        current->next->componentID != id)
        current = current->next;

    if (current->next == NULL)
    {
        cout << "Component not found!\n";
        return;
    }

    ComponentNode* temp = current->next;
    current->next = temp->next;
    delete temp;

    cout << "Component deleted successfully!\n";
}

void traversalList()
{
    ComponentNode* current = head;

    if (current == NULL)
    {
        cout << "Component list is empty!\n";
        return;
    }

    cout << "\nLinked List Traversal:\n";

    while (current != NULL)
    {
        cout << current->componentID << " -> ";
        current = current->next;
    }

    cout << "NULL\n";
}

void displayComponents()
{
    if (head == NULL)
    {
        cout << "No components found.\n";
        return;
    }

    ComponentNode* current = head;

    cout << "\nAll Repair Components:\n";

    while (current != NULL)
    {
        cout << "\nComponent ID: " << current->componentID << endl;
        cout << "Ticket ID: " << current->ticketID << endl;
        cout << "Component Name: " << current->componentName << endl;
        cout << "Quantity: " << current->quantity << endl;
        cout << "--------------------------\n";

        current = current->next;
    }
}

void sortComponents()
{
    if (head == NULL || head->next == NULL)
    {
        cout << "Not enough components to sort.\n";
        return;
    }

    ComponentNode* current;
    ComponentNode* index;

    int tempID;
    int tempTicketID;
    int tempQuantity;
    string tempName;

    // Sort components by quantity in ascending order
    for (current = head; current->next != NULL; current = current->next)
    {
        for (index = current->next; index != NULL; index = index->next)
        {
            if (current->quantity > index->quantity)
            {
                tempID = current->componentID;
                current->componentID = index->componentID;
                index->componentID = tempID;

                tempTicketID = current->ticketID;
                current->ticketID = index->ticketID;
                index->ticketID = tempTicketID;

                tempQuantity = current->quantity;
                current->quantity = index->quantity;
                index->quantity = tempQuantity;

                tempName = current->componentName;
                current->componentName = index->componentName;
                index->componentName = tempName;
            }
        }
    }

    cout << "Components sorted by Quantity (ascending).\n";
}

void deleteComponentsByTicket(int ticketID)
{
    ComponentNode* current = head;
    ComponentNode* temp;

    while (head != NULL && head->ticketID == ticketID)
    {
        temp = head;
        head = head->next;
        delete temp;
    }

    current = head;

    while (current != NULL && current->next != NULL)
    {
        if (current->next->ticketID == ticketID)
        {
            temp = current->next;
            current->next = temp->next;
            delete temp;
        }
        else
            current = current->next;
    }
}

// ==================== REPAIR PROBLEM SELECTION ====================

void chooseRepairProblem(TicketNode* ticket)
{
    int choice;

    cout << "\nSelect the Repair Problem:\n";
    cout << "1. Broken Frame\n";
    cout << "2. Broken Lens\n";
    cout << "3. Loose Screw\n";
    cout << "4. Missing Nose Pad\n";
    cout << "5. Bent Frame\n";
    cout << "6. Broken Temple / Arm\n";
    cout << "7. Other\n";

    cout << "\nEnter your choice: ";

    while (!(cin >> choice) || choice < 1 || choice > 7)
    {
        cout << "Invalid choice! Please enter a number from 1 to 7: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    switch (choice)
    {
    case 1:
        ticket->problem = "Broken Frame";
        break;

    case 2:
        ticket->problem = "Broken Lens";
        break;

    case 3:
        ticket->problem = "Loose Screw";
        break;

    case 4:
        ticket->problem = "Missing Nose Pad";
        break;

    case 5:
        ticket->problem = "Bent Frame";
        break;

    case 6:
        ticket->problem = "Broken Temple / Arm";
        break;

    case 7:
        cin.ignore(1000, '\n');
        cout << "Enter the problem description: ";
        getline(cin, ticket->problem);
        break;
    }

    cout << "Selected Problem: " << ticket->problem << endl;
}

// ==================== WORKFLOW FUNCTIONS ====================

int currentRepairID = -1;

void registerNewRepair()
{
    if (isQueueFull())
    {
        cout << "Waiting Queue is full!\n";
        return;
    }

    int id = nextTicketID;

    root = insertTicket(root, id);

    TicketNode* ticket = searchTicket(root, id);

    cin.ignore(1000, '\n');

    cout << "Enter Customer Name: ";
    getline(cin, ticket->customerName);

    cout << "Enter Phone Number: ";
    getline(cin, ticket->phone);

    cout << "Enter Eyewear Type: ";
    getline(cin, ticket->eyewearType);

    chooseRepairProblem(ticket);

    ticket->status = "Waiting";

    enqueue(id);

    nextTicketID++;

    cout << "\nRepair registered successfully!\n";
    cout << "Your Ticket ID is: " << id << endl;
}

void displayWaitingRepairs()
{
    if (isQueueEmpty())
    {
        cout << "No waiting repairs.\n";
        return;
    }

    cout << "\nWaiting Repairs:\n";

    for (int i = front; i <= rear; i++)
    {
        TicketNode* ticket = searchTicket(root, repairQueue[i]);

        if (ticket != NULL)
        {
            cout << "\nTicket ID: " << ticket->ticketID << endl;
            cout << "Customer: " << ticket->customerName << endl;
            cout << "Problem: " << ticket->problem << endl;
            cout << "Status: " << ticket->status << endl;
        }
    }
}

void searchAndDisplayTicket()
{
    int id;

    cout << "Enter Ticket ID: ";
    cin >> id;

    TicketNode* ticket = searchTicket(root, id);

    if (ticket == NULL)
    {
        cout << "Ticket not found!\n";
        return;
    }

    cout << "\nTicket Information:\n";
    cout << "Ticket ID: " << ticket->ticketID << endl;
    cout << "Customer: " << ticket->customerName << endl;
    cout << "Phone: " << ticket->phone << endl;
    cout << "Eyewear Type: " << ticket->eyewearType << endl;
    cout << "Problem: " << ticket->problem << endl;
    cout << "Status: " << ticket->status << endl;
}

void startNextRepair()
{
    if (currentRepairID != -1)
    {
        cout << "There is already a repair in progress!\n";
        return;
    }

    if (isQueueEmpty())
    {
        cout << "No waiting repairs!\n";
        return;
    }

    int id = dequeue();

    TicketNode* ticket = searchTicket(root, id);

    if (ticket == NULL)
    {
        cout << "Ticket not found!\n";
        return;
    }

    ticket->status = "In Progress";
    currentRepairID = id;

    cout << "Repair started successfully!\n";
    cout << "Current Ticket ID: " << currentRepairID << endl;
}

void addRepairComponent()
{
    if (currentRepairID == -1)
    {
        cout << "No repair is currently in progress!\n";
        return;
    }

    string name;
    int quantity;

    cin.ignore(1000, '\n');

    cout << "Enter Component Name: ";
    getline(cin, name);

    cout << "Enter Quantity: ";

    if (!(cin >> quantity))
    {
        cout << "Invalid quantity!\n";
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }

    if (quantity <= 0)
    {
        cout << "Quantity must be greater than zero!\n";
        return;
    }

    insertComponent(currentRepairID, name, quantity);
}

void completeRepair()
{
    if (currentRepairID == -1)
    {
        cout << "No repair is currently in progress!\n";
        return;
    }

    if (isStackFull())
    {
        cout << "Completed Stack is full!\n";
        return;
    }

    TicketNode* ticket = searchTicket(root, currentRepairID);

    if (ticket == NULL)
    {
        cout << "Ticket not found!\n";
        return;
    }

    ticket->status = "Completed";

    pushCompleted(currentRepairID);

    cout << "Repair completed successfully!\n";
    cout << "Ticket ID: " << currentRepairID << endl;

    currentRepairID = -1;
}

void displayRecentCompletions()
{
    displayStack();
}

void searchAndDisplayComponent()
{
    int id;

    cout << "Enter Component ID: ";
    cin >> id;

    ComponentNode* component = searchComponent(id);

    if (component == NULL)
    {
        cout << "Component not found!\n";
        return;
    }

    cout << "\nComponent Information:\n";
    cout << "Component ID: " << component->componentID << endl;
    cout << "Ticket ID: " << component->ticketID << endl;
    cout << "Name: " << component->componentName << endl;
    cout << "Quantity: " << component->quantity << endl;
}

// ==================== UPDATE AND DELETE TICKETS ====================

void updateRepairTicket()
{
    int id;

    cout << "Enter Ticket ID to update: ";
    cin >> id;

    TicketNode* ticket = searchTicket(root, id);

    if (ticket == NULL)
    {
        cout << "Ticket not found!\n";
        return;
    }

    cin.ignore(1000, '\n');

    cout << "Enter New Customer Name: ";
    getline(cin, ticket->customerName);

    cout << "Enter New Phone Number: ";
    getline(cin, ticket->phone);

    cout << "Enter New Eyewear Type: ";
    getline(cin, ticket->eyewearType);

    chooseRepairProblem(ticket);

    cout << "Ticket updated successfully!\n";
}

void deleteRepairTicket()
{
    int id;

    cout << "Enter Ticket ID to delete: ";
    cin >> id;

    TicketNode* ticket = searchTicket(root, id);

    if (ticket == NULL)
    {
        cout << "Ticket not found!\n";
        return;
    }

    if (ticket->status != "Waiting")
    {
        cout << "Cannot delete this ticket!\n";
        cout << "Only waiting tickets can be deleted.\n";
        return;
    }

    removeFromQueue(id);
    deleteComponentsByTicket(id);

    root = deleteTicket(root, id);

    cout << "Ticket deleted successfully!\n";
}

// ==================== MAIN MENU ====================

int main()
{
    int choice;

    do
    {
        cout << "\n====================================\n";
        cout << "   EYEWEAR REPAIR SERVICE CENTER\n";
        cout << "====================================\n";

        cout << "1. Register New Repair\n";
        cout << "2. Display All Repair Tickets\n";
        cout << "3. Search Repair Ticket\n";
        cout << "4. Display Waiting Repairs\n";
        cout << "5. Start Next Repair\n";
        cout << "6. Add Repair Component\n";
        cout << "7. Display All Components\n";
        cout << "8. Complete Current Repair\n";
        cout << "9. View Recent Completions\n";
        cout << "10. Search Component\n";
        cout << "11. Delete Component\n";
        cout << "12. Sort Components\n";
        cout << "13. Display Linked List Traversal\n";
        cout << "14. Update Repair Ticket\n";
        cout << "15. Delete Repair Ticket\n";
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (choice)
        {
        case 1:
            registerNewRepair();
            break;

        case 2:
            if (root == NULL)
                cout << "No repair tickets found.\n";
            else
                displayTickets(root);
            break;

        case 3:
            searchAndDisplayTicket();
            break;

        case 4:
            displayWaitingRepairs();
            break;

        case 5:
            startNextRepair();
            break;

        case 6:
            addRepairComponent();
            break;

        case 7:
            displayComponents();
            break;

        case 8:
            completeRepair();
            break;

        case 9:
            displayRecentCompletions();
            break;

        case 10:
            searchAndDisplayComponent();
            break;

        case 11:
        {
            int id;

            cout << "Enter Component ID to delete: ";
            cin >> id;

            deleteComponent(id);
            break;
        }

        case 12:
            sortComponents();
            break;

        case 13:
            traversalList();
            break;

        case 14:
            updateRepairTicket();
            break;

        case 15:
            deleteRepairTicket();
            break;

        case 0:
            cout << "Thank you for using the system!\n";
            break;

        default:
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
