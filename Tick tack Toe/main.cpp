#include "stb_easy_font.h"
#include <GLFW/glfw3.h>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <queue>
#include <stack>
#include <string>
#include <vector>

using namespace std;

// ==================== GUI CONSTANTS & ENUMS ====================
const int WINDOW_WIDTH = 1000;
const int WINDOW_HEIGHT = 800;

enum Screen {
  MAIN_MENU,
  PART1_MENU,
  PART2_MENU,
  PART3_MENU,
  PART4_MENU,
  PART5_MENU,
  VISUALIZER,
  INPUT_SCREEN,
  EXIT_SCREEN
};

Screen currentScreen = MAIN_MENU;
Screen lastScreen = MAIN_MENU; // Track for "back to previous"
float mouseX = 0, mouseY = 0;
bool leftMouseButtonPressed = false;
bool mouseJustClicked = false; // "One-shot" click detection
string inputBuffer = "";       // Stores user typing
bool isInputActive = false;

// ==================== NODE STRUCTURES ====================
struct Node {
  int data;
  Node *next;
  Node(int val) : data(val), next(nullptr) {}
};

struct DNode {
  int data;
  DNode *next;
  DNode *prev;
  DNode(int val) : data(val), next(nullptr), prev(nullptr) {}
};

struct Patient {
  string name;
  int emergencyLevel;
  Patient *next;
  Patient(string n, int e) : name(n), emergencyLevel(e), next(nullptr) {}
};

struct AVLNode {
  double data;
  AVLNode *left;
  AVLNode *right;
  int height;
  void *address;
  AVLNode(double val, void *addr)
      : data(val), left(nullptr), right(nullptr), height(1), address(addr) {}
};

// ==================== GUI UTILITIES ====================
void drawRect(float x, float y, float w, float h, float r, float g, float b,
              float a = 1.0f) {
  glColor4f(r, g, b, a);
  glBegin(GL_QUADS);
  glVertex2f(x, y);
  glVertex2f(x + w, y);
  glVertex2f(x + w, y + h);
  glVertex2f(x, y + h);
  glEnd();
}

void drawText(float x, float y, const string &text, float scale = 4.0f,
              float r = 1, float g = 1, float b = 1) {
  static char buffer[99999];
  int num_quads = stb_easy_font_print(0, 0, (char *)text.c_str(), NULL, buffer,
                                      sizeof(buffer));

  glPushMatrix();
  glDisable(GL_TEXTURE_2D);
  glDisable(GL_DEPTH_TEST);
  glDisable(GL_LIGHTING);
  glDisable(GL_CULL_FACE);

  // Pixel alignment trick: round to nearest pixel
  glTranslatef((float)(int)x, (float)(int)y, 0);
  glScalef((float)(int)scale, (float)(int)scale, 1.0f);
  glColor3f(r, g, b);

  glEnableClientState(GL_VERTEX_ARRAY);
  glVertexPointer(2, GL_FLOAT, 16, buffer);
  glDrawArrays(GL_QUADS, 0, num_quads * 4);
  glDisableClientState(GL_VERTEX_ARRAY);

  glEnable(GL_DEPTH_TEST); // Restore default
  glPopMatrix();
}

struct Button {
  string label;
  float x, y, w, h;
  float hoverTime = 0.0f;
  bool isHovered = false;

  Button(string l, float _x, float _y, float _w, float _h)
      : label(l), x(_x), y(_y), w(_w), h(_h), hoverTime(0.0f),
        isHovered(false) {}

  void update(float dt) {
    isHovered =
        (mouseX >= x && mouseX <= x + w && mouseY >= y && mouseY <= y + h);
    if (isHovered)
      hoverTime = min(1.0f, hoverTime + dt * 5.0f);
    else
      hoverTime = max(0.0f, hoverTime - dt * 5.0f);
  }

  void render() {
    // Dynamic color: Brighter when hovered
    float r = 0.25f + hoverTime * 0.2f;
    float g = 0.25f + hoverTime * 0.3f;
    float b = 0.45f + hoverTime * 0.4f;

    // Smooth white border for hovered buttons
    if (isHovered) {
      drawRect(x - 2, y - 2, w + 4, h + 4, 1, 1, 1, 0.8f);
    }

    drawRect(x, y, w, h, r, g, b);
    drawText(x + 20, y + 15, label, 2.0f, 1, 1, 1);
  }
};

struct Menu {
  vector<Button> buttons;
  string title;

  void update(float dt) {
    for (auto &b : buttons)
      b.update(dt);
  }

  void render() {
    drawText(50, 50, title, 3.0f, 0.8f, 0.8f, 1.0f);
    for (auto &b : buttons)
      b.render();
  }
};

Menu mainMenu, part1Menu, part2Menu, part3Menu, part4Menu, part5Menu;

void initMenus() {
  mainMenu.title = "DATA STRUCTURES PROJECT";
  mainMenu.buttons = {{"1. Part 1: Array & Linked List", 250, 200, 500, 60},
                      {"2. Part 2: Stack & Queue", 250, 280, 500, 60},
                      {"3. Part 3: Cracking the Code", 250, 360, 500, 60},
                      {"4. Part 4: AVL Trees", 250, 440, 500, 60},
                      {"5. Part 5: Graphs", 250, 520, 500, 60},
                      {"0. Exit", 250, 600, 500, 60}};

  part1Menu.title = "PART 1: ARRAY & LINKED LIST";
  part1Menu.buttons = {{"Q1: Recursive Rotation", 100, 200, 350, 40},
                       {"Q2: Rearrange Signs", 100, 250, 350, 40},
                       {"Q3: Hospital Queue", 100, 300, 350, 40},
                       {"Q4: Palindrome LL", 100, 350, 350, 40},
                       {"Q5: Merge Sorted", 100, 400, 350, 40},
                       {"Q6: Cycle Start", 550, 200, 350, 40},
                       {"Q7: Remove Absents", 550, 250, 350, 40},
                       {"Q8: Delete Target", 550, 300, 350, 40},
                       {"Q9: Deque (DLL)", 550, 350, 350, 40},
                       {"Q10: Merge Sort", 550, 400, 350, 40},
                       {"BACK", 400, 600, 200, 50}};
  part2Menu.title = "PART 2: STACK & QUEUE";
  part2Menu.buttons = {{"Q11: Recursive Sort Stack", 100, 200, 350, 40},
                       {"Q11: CUSTOM INPUT", 550, 200, 350, 40},
                       {"Q12: Balanced Brackets", 100, 250, 350, 40},
                       {"Q12: CUSTOM INPUT", 550, 250, 350, 40},
                       {"Q13: Stack using 2 Queues", 100, 300, 350, 40},
                       {"Q13: CUSTOM INPUT", 550, 300, 350, 40},
                       {"Q14: Train Bogie Sort", 100, 350, 350, 40},
                       {"Q15: Min-Stack", 100, 400, 350, 40},
                       {"BACK", 400, 600, 200, 50}};

  part3Menu.title = "PART 3: CRACKING THE CODE";
  part3Menu.buttons = {{"Q16: Remove Duplicates", 100, 200, 350, 40},
                       {"Q17: Nth to Last", 100, 250, 350, 40},
                       {"Q18: Delete Middle Node", 100, 300, 350, 40},
                       {"Q19: Add Lists", 550, 200, 350, 40},
                       {"Q20: Loop Start", 550, 250, 350, 40},
                       {"BACK", 400, 600, 200, 50}};

  part4Menu.title = "PART 4: AVL TREES";
  part4Menu.buttons = {{"Q21: AVL Sequences", 300, 200, 400, 40},
                       {"Q22: Decimal AVL", 300, 250, 400, 40},
                       {"Q23: Mixed AVL Traversals", 300, 300, 400, 40},
                       {"BACK", 400, 600, 200, 50}};

  part5Menu.title = "PART 5: GRAPHS";
  part5Menu.buttons = {{"Q24: Spanning Tree", 300, 200, 400, 40},
                       {"Q25: BFS Visualizer", 300, 250, 400, 40},
                       {"Q26: DFS Visualizer", 300, 300, 400, 40},
                       {"BACK", 400, 600, 200, 50}};
}

// ==================== VISUALIZER STATE ====================
struct VisualizerState {
  int questionId = 0;
  vector<int> data;
  int currentStep = 0;
  float timer = 0.0f;
  string description;
  bool isActive = false;

  void reset() {
    data.clear();
    currentStep = 0;
    timer = 0.0f;
    description = "";
  }
} vizState;

void drawArrayVisualizer(float dt) {
  float startX = 100, startY = 300;
  float boxSize = 60;
  float padding = 10;

  drawText(100, 100, vizState.description, 3.5f, 1, 1, 0);

  for (int i = 0; i < (int)vizState.data.size(); ++i) {
    float x = startX + i * (boxSize + padding);
    float y = startY;

    // Animate highlight for current step
    float r = 0.2f, g = 0.2f, b = 0.3f;
    if (vizState.currentStep == i) {
      r = 0.6f;
      g = 0.2f;
      b = 0.2f;
    }

    drawRect(x, y, boxSize, boxSize, r, g, b);
    drawText(x + 15, y + 20, to_string(vizState.data[i]), 2.5f);
    drawText(x + 20, y - 30, "[" + to_string(i) + "]", 1.5f, 0.7f, 0.7f, 0.7f);
  }
}

void drawLinkedListVisualizer(float dt) {
  float startX = 100, startY = 400;
  float padding = 100;

  drawText(100, 100, vizState.description, 3.5f, 1, 1, 0);

  for (int i = 0; i < (int)vizState.data.size(); ++i) {
    float x = startX + i * padding;
    float y = startY;

    // Draw node (circleish)
    float r = 0.2f, g = 0.4f, b = 0.6f;
    if (vizState.currentStep == i) {
      r = 0.8f;
      g = 0.4f;
      b = 0.2f;
    }

    drawRect(x - 30, y - 30, 60, 60, r, g,
             b); // Using rect as simple circle replacement
    drawText(x - 10, y - 10, to_string(vizState.data[i]), 2.5f);

    // Draw arrow to next node
    if (i < (int)vizState.data.size() - 1) {
      drawRect(x + 30, y - 2, padding - 60, 4, 1, 1, 1);
      drawRect(x + padding - 40, y - 10, 10, 20, 1, 1, 1); // Arrow head
    } else {
      drawText(x + 40, y - 10, "NULL", 2.0f, 1, 0, 0);
    }
  }
}

void drawStackQueueVisualizer(float dt) {
  float startX = 400, startY = 600;
  float boxWidth = 200, boxHeight = 40;
  float padding = 5;

  drawText(100, 100, vizState.description, 3.5f, 1, 1, 0);

  for (int i = 0; i < (int)vizState.data.size(); ++i) {
    float x = startX;
    float y = startY - i * (boxHeight + padding);

    float r = 0.3f, g = 0.3f, b = 0.5f;
    if (vizState.currentStep == i) {
      r = 0.7f;
      g = 0.5f;
      b = 0.2f;
    }

    drawRect(x, y, boxWidth, boxHeight, r, g, b);
    drawText(x + 80, y + 10, to_string(vizState.data[i]), 2.5f);
  }

  // Draw stack container lines
  drawRect(startX - 5, startY - 400, 5, 450, 0.8f, 0.8f, 0.8f);
  drawRect(startX + boxWidth, startY - 400, 5, 450, 0.8f, 0.8f, 0.8f);
  drawRect(startX - 5, startY + boxHeight, boxWidth + 10, 5, 0.8f, 0.8f, 0.8f);
}

void drawTreeVisualizer(float x, float y, int idx, float xOffset) {
  if (idx >= (int)vizState.data.size())
    return;

  float nodeSize = 40;
  float r = 0.2f, g = 0.6f, b = 0.4f;

  // Draw edges to children
  int leftIdx = 2 * idx + 1;
  int rightIdx = 2 * idx + 2;
  if (leftIdx < (int)vizState.data.size()) {
    drawRect(x - xOffset, y + 80, xOffset, 2, 1, 1, 1);
    drawTreeVisualizer(x - xOffset, y + 80, leftIdx, xOffset / 2);
  }
  if (rightIdx < (int)vizState.data.size()) {
    drawRect(x, y + 80, xOffset, 2, 1, 1, 1);
    drawTreeVisualizer(x + xOffset, y + 80, rightIdx, xOffset / 2);
  }

  drawRect(x - nodeSize / 2, y - nodeSize / 2, nodeSize, nodeSize, r, g, b);
  drawText(x - 10, y - 10, to_string(vizState.data[idx]), 2.0f);
}

void drawGraphVisualizer(float dt) {
  float nodesX[] = {200, 400, 600, 400};
  float nodesY[] = {300, 200, 300, 500};
  int n = 4;

  drawText(100, 100, vizState.description, 3.5f, 1, 1, 0);

  // Draw edges
  glColor3f(1, 1, 1);
  glBegin(GL_LINES);
  glVertex2f(200, 300);
  glVertex2f(400, 200);
  glVertex2f(200, 300);
  glVertex2f(600, 300);
  glVertex2f(400, 200);
  glVertex2f(400, 500);
  glVertex2f(600, 300);
  glVertex2f(400, 500);
  glEnd();

  for (int i = 0; i < n; i++) {
    float r = 0.5f, g = 0.3f, b = 0.7f;
    if (vizState.currentStep == i) {
      r = 1.0f;
      g = 1.0f;
      b = 0.0f;
    }
    drawRect(nodesX[i] - 20, nodesY[i] - 20, 40, 40, r, g, b);
    drawText(nodesX[i] - 5, nodesY[i] - 10, to_string(i), 2.5f);
  }
}

// ==================== UTILITY FUNCTIONS ====================
void printList(Node *head) {
  while (head) {
    cout << head->data;
    if (head->next)
      cout << " -> ";
    head = head->next;
  }
  cout << endl;
}

Node *createList(int arr[], int n) {
  if (n == 0)
    return nullptr;
  Node *head = new Node(arr[0]);
  Node *curr = head;
  for (int i = 1; i < n; i++) {
    curr->next = new Node(arr[i]);
    curr = curr->next;
  }
  return head;
}

// ==================== MANUAL INPUT HELPERS ====================
void getArrayInput(int arr[], int &n) {
  cout << "Enter number of elements: ";
  cin >> n;
  cout << "Enter " << n << " elements: ";
  for (int i = 0; i < n; i++)
    cin >> arr[i];
}

Node *getLinkedListInput() {
  int n;
  cout << "Enter number of nodes: ";
  cin >> n;
  if (n <= 0)
    return nullptr;
  int *tempArr = new int[n];
  cout << "Enter " << n << " values: ";
  for (int i = 0; i < n; i++)
    cin >> tempArr[i];
  Node *head = createList(tempArr, n);
  delete[] tempArr;
  return head;
}

int getChoice() {
  cout << "\nChoose Input Method:\n1. Manual Input\n2. Use Hardcoded "
          "(Assignment Demo)\nChoice: ";
  int c;
  cin >> c;
  return c;
}

// ==================== PART 1: ARRAY & LINKED LIST ====================

// Q1: Rotate Array Recursive
void reverseArray(int arr[], int start, int end) {
  if (start >= end)
    return;
  int temp = arr[start];
  arr[start] = arr[end];
  arr[end] = temp;
  reverseArray(arr, start + 1, end - 1);
}

void rotateArrayRecursive(int arr[], int n, int k) {
  k = k % n;
  reverseArray(arr, 0, n - 1);
  reverseArray(arr, 0, k - 1);
  reverseArray(arr, k, n - 1);
}

// Q2: Rearrange Negative Before Positive
void rearrangeArray(int arr[], int n) {
  int writePos = 0;
  for (int i = 0; i < n; i++) {
    if (arr[i] < 0) {
      if (i != writePos) {
        int temp = arr[i];
        for (int j = i; j > writePos; j--) {
          arr[j] = arr[j - 1];
        }
        arr[writePos] = temp;
      }
      writePos++;
    }
  }
}

// Q3: Hospital Priority Queue
class HospitalQueue {
private:
  Patient *front;
  Patient *tail;

public:
  HospitalQueue() : front(nullptr), tail(nullptr) {}

  void insertPriority(string name, int emergencyLevel) {
    Patient *newPatient = new Patient(name, emergencyLevel);

    if (front == nullptr) {
      front = tail = newPatient;
      cout << "Inserted " << name << " (Level " << emergencyLevel
           << ") as first patient\n";
      return;
    }

    if (emergencyLevel < front->emergencyLevel) {
      newPatient->next = front;
      front = newPatient;
      cout << "Inserted " << name << " (Level " << emergencyLevel
           << ") at front\n";
      return;
    }

    Patient *curr = front;
    while (curr->next != nullptr &&
           curr->next->emergencyLevel <= emergencyLevel) {
      curr = curr->next;
    }

    newPatient->next = curr->next;
    curr->next = newPatient;

    if (newPatient->next == nullptr) {
      tail = newPatient;
    }
    cout << "Inserted " << name << " (Level " << emergencyLevel << ")\n";
  }

  void display() {
    if (!front) {
      cout << "Queue is empty\n";
      return;
    }
    cout << "Hospital Queue: ";
    Patient *temp = front;
    while (temp) {
      cout << temp->name << "(" << temp->emergencyLevel << ")";
      if (temp->next)
        cout << " -> ";
      temp = temp->next;
    }
    cout << endl;
  }
};

// Q4: Palindrome Detection
Node *reverseList(Node *head) {
  Node *prev = nullptr;
  Node *curr = head;
  while (curr) {
    Node *next = curr->next;
    curr->next = prev;
    prev = curr;
    curr = next;
  }
  return prev;
}

bool isPalindrome(Node *head) {
  if (!head || !head->next)
    return true;

  Node *slow = head;
  Node *fast = head;

  while (fast->next && fast->next->next) {
    slow = slow->next;
    fast = fast->next->next;
  }

  Node *secondHalf = reverseList(slow->next);
  Node *firstHalf = head;
  Node *temp = secondHalf;

  bool result = true;
  while (temp) {
    if (firstHalf->data != temp->data) {
      result = false;
      break;
    }
    firstHalf = firstHalf->next;
    temp = temp->next;
  }

  slow->next = reverseList(secondHalf);
  return result;
}

// Q5: Merge Two Sorted Lists
Node *mergeSortedLists(Node *l1, Node *l2) {
  if (!l1)
    return l2;
  if (!l2)
    return l1;

  Node *head = nullptr;
  if (l1->data <= l2->data) {
    head = l1;
    l1 = l1->next;
  } else {
    head = l2;
    l2 = l2->next;
  }

  Node *curr = head;
  while (l1 && l2) {
    if (l1->data <= l2->data) {
      curr->next = l1;
      l1 = l1->next;
    } else {
      curr->next = l2;
      l2 = l2->next;
    }
    curr = curr->next;
  }

  curr->next = l1 ? l1 : l2;
  return head;
}

// Q6: Floyd's Cycle Detection
Node *detectCycle(Node *head) {
  if (!head || !head->next)
    return nullptr;

  Node *slow = head;
  Node *fast = head;

  while (fast && fast->next) {
    slow = slow->next;
    fast = fast->next->next;
    if (slow == fast)
      break;
  }

  if (!fast || !fast->next)
    return nullptr;

  slow = head;
  while (slow != fast) {
    slow = slow->next;
    fast = fast->next;
  }

  return slow;
}

// Q7: Remove Consecutive Absents
void removeConsecutiveAbsents(Node *&head, int k) {
  while (head && head->data == 0) {
    int count = 0;
    Node *temp = head;
    while (temp && temp->data == 0) {
      count++;
      temp = temp->next;
    }
    if (count >= k) {
      while (count-- > 0) {
        Node *del = head;
        head = head->next;
        delete del;
      }
    } else {
      break;
    }
  }

  if (!head)
    return;

  Node *curr = head;
  while (curr && curr->next) {
    int count = 0;
    Node *temp = curr->next;
    Node *start = temp;

    while (temp && temp->data == 0) {
      count++;
      temp = temp->next;
    }

    if (count >= k) {
      curr->next = temp;
      while (start != temp) {
        Node *del = start;
        start = start->next;
        delete del;
      }
    } else {
      curr = curr->next;
    }
  }
}

// Q8: Delete Node Without Head
void deleteNode(Node *node) {
  if (!node)
    return;
  if (!node->next) {
    cout << "SAFE HANDLER: Cannot delete tail node in Singly Linked List "
            "without head/prev pointer!\n";
    cout << "Reason: The previous node's 'next' must be nullified to maintain "
            "integrity.\n";
    return;
  }
  Node *temp = node->next;
  node->data = temp->data;
  node->next = temp->next;
  delete temp;
  cout << "Node deleted successfully (copied next node's data)\n";
}

// Q9: Deque Operations
class Deque {
private:
  DNode *front;
  DNode *rear;

public:
  Deque() : front(nullptr), rear(nullptr) {}

  void insertFront(int data) {
    DNode *newNode = new DNode(data);
    if (!front) {
      front = rear = newNode;
    } else {
      newNode->next = front;
      front->prev = newNode;
      front = newNode;
    }
    cout << "Inserted " << data << " at front\n";
  }

  void insertRear(int data) {
    DNode *newNode = new DNode(data);
    if (!rear) {
      front = rear = newNode;
    } else {
      newNode->prev = rear;
      rear->next = newNode;
      rear = newNode;
    }
    cout << "Inserted " << data << " at rear\n";
  }

  void removeFront() {
    if (!front) {
      cout << "Underflow Control: Deque is already empty!\n";
      return;
    }
    DNode *temp = front;
    cout << "Transition: Removing front node " << temp->data
         << ". Updating front pointer and nullifying new front->prev.\n";
    front = front->next;
    if (front)
      front->prev = nullptr;
    else
      rear = nullptr;
    delete temp;
  }

  void removeRear() {
    if (!rear) {
      cout << "Underflow Control: Deque is already empty!\n";
      return;
    }
    DNode *temp = rear;
    cout << "Transition: Removing rear node " << temp->data
         << ". Updating rear pointer and nullifying new rear->next.\n";
    rear = rear->prev;
    if (rear)
      rear->next = nullptr;
    else
      front = nullptr;
    delete temp;
  }

  void display() {
    if (!front) {
      cout << "Deque is empty\n";
      return;
    }
    cout << "Deque: ";
    DNode *temp = front;
    while (temp) {
      cout << temp->data;
      if (temp->next)
        cout << " <-> ";
      temp = temp->next;
    }
    cout << endl;
  }
};

// Q10: Merge Sort for Linked List
Node *findMiddle(Node *head) {
  Node *slow = head;
  Node *fast = head->next;
  while (fast && fast->next) {
    slow = slow->next;
    fast = fast->next->next;
  }
  return slow;
}

bool isSorted(Node *head) {
  if (!head || !head->next)
    return true;
  while (head->next) {
    if (head->data > head->next->data)
      return false;
    head = head->next;
  }
  return true;
}

Node *mergeSort(Node *head) {
  if (!head || !head->next)
    return head;

  // Optimization: Detect if list is already sorted (covers 'sorted halfway'
  // logic)
  if (isSorted(head)) {
    cout << "(Optimization: List already sorted, skipping recursion)\n";
    return head;
  }

  Node *mid = findMiddle(head);
  Node *right = mid->next;
  mid->next = nullptr;

  Node *left = mergeSort(head);
  right = mergeSort(right);

  return mergeSortedLists(left, right);
}

// ==================== PART 2: STACK & QUEUE ====================

struct StackNode {
  int data;
  int minVal;
  StackNode *next;
  StackNode(int d, int m) : data(d), minVal(m), next(nullptr) {}
};

// Q11: Sort Stack Recursively
void sortedInsert(StackNode *&top, int val) {
  if (!top || val > top->data) {
    cout << "  (Pushing " << val << " back into sorted position)\n";
    StackNode *newNode = new StackNode(val, 0);
    newNode->next = top;
    top = newNode;
    return;
  }
  int temp = top->data;
  cout << "  (Popping " << temp << " to find spot for " << val << ")\n";
  StackNode *t = top;
  top = top->next;
  delete t;
  sortedInsert(top, val);
  StackNode *newNode = new StackNode(temp, 0);
  newNode->next = top;
  top = newNode;
}

void sortStack(StackNode *&top) {
  if (!top)
    return;
  int temp = top->data;
  StackNode *t = top;
  top = top->next;
  delete t;
  sortStack(top);
  sortedInsert(top, temp);
}

void printStack(StackNode *top) {
  if (!top) {
    cout << "Stack is empty\n";
    return;
  }
  cout << "Stack (top to bottom): ";
  while (top) {
    cout << top->data << " ";
    top = top->next;
  }
  cout << endl;
}

// Q12: Balanced Brackets Checker
bool isMatchingPair(char open, char close) {
  return (open == '(' && close == ')') || (open == '{' && close == '}') ||
         (open == '[' && close == ']') || (open == '<' && close == '>');
}

string checkBalancedBrackets(string expr) {
  StackNode *stack = nullptr;

  for (size_t i = 0; i < expr.length(); i++) {
    char ch = expr[i];

    if (ch == '(' || ch == '{' || ch == '[' || ch == '<') {
      StackNode *newNode = new StackNode(ch, 0);
      newNode->next = stack;
      stack = newNode;
    } else if (ch == ')' || ch == '}' || ch == ']' || ch == '>') {
      if (!stack) {
        return "Error: Extra closing bracket '" + string(1, ch) +
               "' at position " + to_string(i);
      }
      char top = stack->data;
      if (!isMatchingPair(top, ch)) {
        return "Error: Expected closing for '" + string(1, top) +
               "' but found '" + string(1, ch) + "' at position " +
               to_string(i);
      }
      StackNode *temp = stack;
      stack = stack->next;
      delete temp;
    }
  }

  if (stack) {
    return "Error: Unclosed bracket '" + string(1, stack->data) + "'";
  }

  return "Valid: All brackets balanced";
}

// Q13: Stack Using 2 Queues
class StackUsing2Queues {
private:
  queue<int> q1, q2;

public:
  void push(int val) {
    q2.push(val);
    while (!q1.empty()) {
      q2.push(q1.front());
      q1.pop();
    }
    swap(q1, q2);
    cout << "Pushed " << val << " (O(n) operation)\n";
  }

  void pop() {
    if (q1.empty()) {
      cout << "Stack underflow!\n";
      return;
    }
    cout << "Popped " << q1.front() << " (O(1) operation)\n";
    q1.pop();
  }

  int top() { return q1.empty() ? -1 : q1.front(); }

  void display() {
    if (q1.empty()) {
      cout << "Stack is empty\n";
      return;
    }
    queue<int> temp = q1;
    cout << "Stack (top to bottom): ";
    while (!temp.empty()) {
      cout << temp.front() << " ";
      temp.pop();
    }
    cout << endl;
  }
};

// Q14: Sort Train Bogies
void sortTrainBogies(queue<int> &mainQueue) {
  stack<int> st;
  queue<int> auxQueue;

  cout << "Original queue: ";
  queue<int> temp = mainQueue;
  while (!temp.empty()) {
    cout << temp.front() << " ";
    temp.pop();
  }
  cout << endl;

  while (!mainQueue.empty()) {
    int current = mainQueue.front();
    mainQueue.pop();

    while (!st.empty() && st.top() > current) {
      auxQueue.push(st.top());
      st.pop();
    }
    st.push(current);
  }

  while (!st.empty()) {
    auxQueue.push(st.top());
    st.pop();
  }

  mainQueue = auxQueue;

  cout << "Sorted queue: ";
  temp = mainQueue;
  while (!temp.empty()) {
    cout << temp.front() << " ";
    temp.pop();
  }
  cout << endl;
}

// Q15: Min Stack
class MinStack {
private:
  StackNode *top;

public:
  MinStack() : top(nullptr) {}

  void push(int val) {
    int newMin = (!top) ? val : min(val, top->minVal);
    StackNode *newNode = new StackNode(val, newMin);
    newNode->next = top;
    top = newNode;
    cout << "Pushed " << val << ". [Logic: New min is min(" << val
         << ", prevMin " << (top->next ? to_string(top->next->minVal) : "inf")
         << ") = " << newMin << "]\n";
  }

  void pop() {
    if (!top) {
      cout << "Stack underflow!\n";
      return;
    }
    cout << "Popped " << top->data << endl;
    StackNode *temp = top;
    top = top->next;
    delete temp;
  }

  int getMin() {
    if (!top) {
      cout << "Stack is empty!\n";
      return -1;
    }
    return top->minVal;
  }

  void display() {
    if (!top) {
      cout << "Stack is empty\n";
      return;
    }
    StackNode *temp = top;
    cout << "Stack (Data, Min): ";
    while (temp) {
      cout << "(" << temp->data << "," << temp->minVal << ") ";
      temp = temp->next;
    }
    cout << endl;
  }
};

// ==================== PART 3: CRACKING THE CODE ====================

// Q16: Remove Duplicates
void removeDuplicates(Node *head) {
  if (!head)
    return;

  Node *curr = head;
  while (curr) {
    Node *runner = curr;
    while (runner->next) {
      if (runner->next->data == curr->data) {
        Node *temp = runner->next;
        runner->next = runner->next->next;
        delete temp;
      } else {
        runner = runner->next;
      }
    }
    curr = curr->next;
  }
}

// Q17: Find Nth to Last
Node *findNthToLast(Node *head, int n) {
  Node *p1 = head;
  Node *p2 = head;

  for (int i = 0; i < n; i++) {
    if (!p1)
      return nullptr;
    p1 = p1->next;
  }

  while (p1) {
    p1 = p1->next;
    p2 = p2->next;
  }

  return p2;
}

// Q18: Delete Middle Node (same as Q8)

// Q19: Add Two Numbers
Node *addTwoNumbers(Node *l1, Node *l2) {
  Node *dummyHead = new Node(0);
  Node *curr = dummyHead;
  int carry = 0;

  while (l1 || l2 || carry) {
    int sum = carry;
    if (l1) {
      sum += l1->data;
      l1 = l1->next;
    }
    if (l2) {
      sum += l2->data;
      l2 = l2->next;
    }

    carry = sum / 10;
    curr->next = new Node(sum % 10);
    curr = curr->next;
  }

  return dummyHead->next;
}

// Q20: Find Loop Start (same as Q6)

// ==================== PART 4: AVL TREE ====================

int height(AVLNode *node) { return node ? node->height : 0; }

int getBalance(AVLNode *node) {
  return node ? height(node->left) - height(node->right) : 0;
}

AVLNode *rightRotate(AVLNode *y) {
  AVLNode *x = y->left;
  AVLNode *T2 = x->right;
  x->right = y;
  y->left = T2;
  y->height = max(height(y->left), height(y->right)) + 1;
  x->height = max(height(x->left), height(x->right)) + 1;
  cout << "Right rotation at " << y->data << endl;
  return x;
}

AVLNode *leftRotate(AVLNode *x) {
  AVLNode *y = x->right;
  AVLNode *T2 = y->left;
  y->left = x;
  x->right = T2;
  x->height = max(height(x->left), height(x->right)) + 1;
  y->height = max(height(y->left), height(y->right)) + 1;
  cout << "Left rotation at " << x->data << endl;
  return y;
}

AVLNode *insertAVL(AVLNode *node, double key, void *addr) {
  if (!node)
    return new AVLNode(key, addr);

  if (key < node->data)
    node->left = insertAVL(node->left, key, addr);
  else if (key > node->data)
    node->right = insertAVL(node->right, key, addr);
  else
    return node;

  node->height = 1 + max(height(node->left), height(node->right));
  int balance = getBalance(node);

  if (balance > 1 && key < node->left->data)
    return rightRotate(node);

  if (balance < -1 && key > node->right->data)
    return leftRotate(node);

  if (balance > 1 && key > node->left->data) {
    node->left = leftRotate(node->left);
    return rightRotate(node);
  }

  if (balance < -1 && key < node->right->data) {
    node->right = rightRotate(node->right);
    return leftRotate(node);
  }

  return node;
}

AVLNode *minValueNode(AVLNode *node) {
  AVLNode *current = node;
  while (current->left != nullptr)
    current = current->left;
  return current;
}

AVLNode *deleteNodeAVL(AVLNode *root, double key) {
  if (root == nullptr)
    return root;

  if (key < root->data)
    root->left = deleteNodeAVL(root->left, key);
  else if (key > root->data)
    root->right = deleteNodeAVL(root->right, key);
  else {
    if ((root->left == nullptr) || (root->right == nullptr)) {
      AVLNode *temp = root->left ? root->left : root->right;
      if (temp == nullptr) {
        temp = root;
        root = nullptr;
      } else
        *root = *temp;
      delete temp;
    } else {
      AVLNode *temp = minValueNode(root->right);
      root->data = temp->data;
      root->address = temp->address;
      root->right = deleteNodeAVL(root->right, temp->data);
    }
  }

  if (root == nullptr)
    return root;

  root->height = 1 + max(height(root->left), height(root->right));
  int balance = getBalance(root);

  if (balance > 1 && getBalance(root->left) >= 0)
    return rightRotate(root);
  if (balance > 1 && getBalance(root->left) < 0) {
    root->left = leftRotate(root->left);
    return rightRotate(root);
  }
  if (balance < -1 && getBalance(root->right) <= 0)
    return leftRotate(root);
  if (balance < -1 && getBalance(root->right) > 0) {
    root->right = rightRotate(root->right);
    return leftRotate(root);
  }

  return root;
}

void inorder(AVLNode *root) {
  if (root) {
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
  }
}

void preorder(AVLNode *root) {
  if (root) {
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
  }
}

void postorder(AVLNode *root) {
  if (root) {
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
  }
}

// ==================== PART 5: GRAPHS ====================

void addEdge(int adj[][10], int u, int v) { adj[u][v] = 1; }

void BFS(int adj[][10], int vertices, int start) {
  bool visited[10] = {false};
  queue<int> q;

  visited[start] = true;
  q.push(start);

  cout << "BFS Traversal: ";
  while (!q.empty()) {
    int node = q.front();
    q.pop();
    cout << node << " ";

    for (int i = 0; i < vertices; i++) {
      if (adj[node][i] && !visited[i]) {
        visited[i] = true;
        q.push(i);
      }
    }
  }
  cout << endl;
}

void DFSUtil(int adj[][10], int vertices, int node, bool visited[]) {
  visited[node] = true;
  cout << node << " ";

  for (int i = 0; i < vertices; i++) {
    if (adj[node][i] && !visited[i]) {
      DFSUtil(adj, vertices, i, visited);
    }
  }
}

void DFS(int adj[][10], int vertices, int start) {
  bool visited[10] = {false};
  cout << "DFS Traversal: ";
  DFSUtil(adj, vertices, start, visited);
  cout << endl;
}

// ==================== MAIN MENU ====================

void displayMainMenu() {
  cout << "\n|===========================================================|\n";
  cout << "        DATA STRUCTURES PROJECT - ALL FUNCTIONS               |\n";
  cout << "  |===========================================================|\n";
  cout << "\n| 1. PART 1: Array & Linked List                             |\n";
  cout << "| 2. PART 2: Stack & Queue                                   |\n";
  cout << "| 3. PART 3: Cracking the Code                               |\n";
  cout << "| 4. PART 4: AVL Trees                                       |\n";
  cout << "| 5. PART 5: Graphs                                          |\n";
  cout << "|============================================================|\n";
  cout << "\n  0. Exit Program\n";
  cout << "\n+==========================================================|\n";
  cout << "Enter your choice: ";
}

void displayPart1Menu() {
  cout << "\n|================ PART 1: Array & Linked List ================|\n";
  cout << "|  1.  Rotate Array by K positions (Recursive)               |\n";
  cout << "|  2.  Rearrange Negative Before Positive                    |\n";
  cout << "|  3.  Hospital Priority Queue                               |\n";
  cout << "|  4.  Palindrome Detection (O(n) time, O(1) space)          |\n";
  cout << "|  5.  Merge Two Sorted Lists                                |\n";
  cout << "|  6.  Floyd's Cycle Detection                               |\n";
  cout << "|  7.  Remove Consecutive Absents                            |\n";
  cout << "|  8.  Delete Node Without Head                              |\n";
  cout << "|  9.  Deque Operations                                      |\n";
  cout << "|  10. Merge Sort Linked List                                |\n";
  cout << "|  0.  Back to Main Menu                                     |\n";
  cout << "|============================================================|\n";
  cout << "Enter your choice: ";
}

// ==================== GUI CALLBACKS ====================
void char_callback(GLFWwindow *window, unsigned int codepoint) {
  if (codepoint < 128 && inputBuffer.length() < 50) {
    inputBuffer += (char)codepoint;
  }
}

void key_callback(GLFWwindow *window, int key, int scancode, int action,
                  int mods) {
  if (action == GLFW_PRESS || action == GLFW_REPEAT) {
    if (key == GLFW_KEY_BACKSPACE && !inputBuffer.empty()) {
      inputBuffer.pop_back();
    }
  }
}

void mouse_callback(GLFWwindow *window, double xpos, double ypos) {
  mouseX = (float)xpos;
  mouseY = (float)ypos;
}

void mouse_button_callback(GLFWwindow *window, int button, int action,
                           int mods) {
  if (button == GLFW_MOUSE_BUTTON_LEFT) {
    if (action == GLFW_PRESS) {
      leftMouseButtonPressed = true;
      mouseJustClicked = true;
    } else if (action == GLFW_RELEASE) {
      leftMouseButtonPressed = false;
    }
  }
}

int main() {
  if (!glfwInit())
    return -1;

  glfwWindowHint(GLFW_SAMPLES, 4); // Anti-aliasing
  GLFWwindow *window =
      glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT,
                       "Data Structures Visualizer Pro", NULL, NULL);
  if (!window) {
    glfwTerminate();
    return -1;
  }

  glfwMakeContextCurrent(window);

  glfwSetCursorPosCallback(window, mouse_callback);
  glfwSetMouseButtonCallback(window, mouse_button_callback);
  glfwSetCharCallback(window, char_callback);
  glfwSetKeyCallback(window, key_callback);

  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(0, WINDOW_WIDTH, WINDOW_HEIGHT, 0, -1, 1);
  glMatrixMode(GL_MODELVIEW);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  initMenus();
  float lastTime = (float)glfwGetTime();

  while (!glfwWindowShouldClose(window)) {
    float currentTime = (float)glfwGetTime();
    float dt = currentTime - lastTime;
    lastTime = currentTime;

    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    Menu *activeMenu = nullptr;
    switch (currentScreen) {
    case MAIN_MENU:
      activeMenu = &mainMenu;
      break;
    case PART1_MENU:
      activeMenu = &part1Menu;
      break;
    case PART2_MENU:
      activeMenu = &part2Menu;
      break;
    case PART3_MENU:
      activeMenu = &part3Menu;
      break;
    case PART4_MENU:
      activeMenu = &part4Menu;
      break;
    case PART5_MENU:
      activeMenu = &part5Menu;
      break;
    case INPUT_SCREEN: {
      drawText(200, 200, "TYPE VALUES (COMMA SEPARATED):", 3.0f, 1, 1, 0);
      drawRect(200, 250, 600, 60, 0.2f, 0.2f, 0.3f);
      drawText(210, 260, inputBuffer + "|", 3.0f, 1, 1, 1);

      Button submitBtn("SUBMIT & START", 250, 400, 500, 60);
      submitBtn.update(dt);
      submitBtn.render();
      if (mouseJustClicked && submitBtn.isHovered) {
        mouseJustClicked = false;
        // Simple parser
        vizState.data.clear();
        string val = "";
        for (char c : inputBuffer) {
          if (c == ',' || c == ' ') {
            if (!val.empty())
              vizState.data.push_back(stoi(val));
            val = "";
          } else if (isdigit(c) || c == '-') {
            val += c;
          }
        }
        if (!val.empty())
          vizState.data.push_back(stoi(val));

        if (vizState.data.empty())
          vizState.data = {1, 2, 3, 4, 5}; // Fallback

        currentScreen = VISUALIZER;
      }

      Button cancelBtn("CANCEL", 250, 480, 500, 60);
      cancelBtn.update(dt);
      cancelBtn.render();
      if (mouseJustClicked && cancelBtn.isHovered) {
        mouseJustClicked = false;
        currentScreen = lastScreen;
      }
    } break;
    case EXIT_SCREEN:
      glfwSetWindowShouldClose(window, GL_TRUE);
      break;
    case VISUALIZER:
      break; // Handled separately
    }

    if (activeMenu) {
      activeMenu->update(dt);
      activeMenu->render();

      if (mouseJustClicked) { // Use one-shot click
        for (size_t i = 0; i < activeMenu->buttons.size(); ++i) {
          if (activeMenu->buttons[i].isHovered) {
            mouseJustClicked = false; // Consume click
            if (activeMenu->buttons[i].label.find("CUSTOM INPUT") !=
                string::npos) {
              inputBuffer = "";
              lastScreen = currentScreen;
              int pid = (int)(currentScreen - PART1_MENU);
              int qid = (int)i / 2 + 1; // Map CUSTOM buttons to qids
              vizState.questionId = pid * 100 + qid;
              currentScreen = INPUT_SCREEN;
            } else if (currentScreen == MAIN_MENU) {
              if (i == 5)
                currentScreen = EXIT_SCREEN;
              else
                currentScreen = (Screen)(PART1_MENU + i);
            } else if (activeMenu->buttons[i].label == "BACK") {
              currentScreen = MAIN_MENU;
            } else {
              vizState.reset();
              int pid = (int)(currentScreen - PART1_MENU);
              int qid = (int)i + 1;
              vizState.questionId = pid * 100 + qid;
              vizState.isActive = true;
              lastScreen = currentScreen; // Save current part screen
              currentScreen = VISUALIZER;

              // Initialize demo data for visualizer
              if (pid == 0) {
                if (qid == 1) {
                  vizState.data = {1, 2, 3, 4, 5};
                  vizState.description = "Q1: ROTATE ARRAY (RECURSIVE)";
                } else if (qid == 2) {
                  vizState.data = {-5, 3, -2, 7, -1};
                  vizState.description = "Q2: REARRANGE SIGNS (STABLE)";
                } else if (qid == 3) {
                  vizState.data = {3, 1, 5, 2};
                  vizState.description = "Q3: HOSPITAL PRIORITY QUEUE";
                } else if (qid == 4) {
                  vizState.data = {1, 2, 3, 2, 1};
                  vizState.description = "Q4: PALINDROME LL CHECK";
                } else if (qid == 5) {
                  vizState.data = {1, 4, 6, 2, 3, 5};
                  vizState.description = "Q5: MERGE SORTED LISTS";
                } else if (qid == 6) {
                  vizState.data = {1, 2, 3, 4};
                  vizState.description = "Q6: FLOYD'S CYCLE DETECTION";
                } else if (qid == 7) {
                  vizState.data = {1, 0, 0, 1, 0};
                  vizState.description = "Q7: REMOVE ABSENTS (K=2)";
                } else if (qid == 8) {
                  vizState.data = {10, 20, 30, 40};
                  vizState.description = "Q8: DELETE NODE (WITHOUT HEAD)";
                } else if (qid == 9) {
                  vizState.data = {10, 20};
                  vizState.description = "Q9: DEQUE (INSERT REAR)";
                } else if (qid == 10) {
                  vizState.data = {4, 1, 3, 2};
                  vizState.description = "Q10: MERGE SORT (RECURSIVE)";
                }
              } else if (pid == 1) { // Part 2
                if (qid == 1) {
                  vizState.data = {3, 1, 4, 2};
                  vizState.description = "Q11: SORT STACK RECURSIVELY";
                } else if (qid == 3) {
                  vizState.data = {5, 7, 1, 3};
                  vizState.description = "Q13: STACK USING 2 QUEUES";
                }
              } else if (pid == 2) { // Part 3
                if (qid == 1) {
                  vizState.data = {1, 3, 2, 3, 1, 4};
                  vizState.description = "Q16: REMOVE DUPLICATES (O(n^2))";
                } else if (qid == 5) {
                  vizState.data = {1, 2, 3};
                  vizState.description = "Q20: FIND LOOP START (FLOYD'S)";
                }
              } else if (pid == 3) { // Part 4
                vizState.data = {10, 5, 20, 2, 7, 15, 25};
                vizState.description = "Q21-23: AVL TREE BALANCING";
              } else if (pid == 4) { // Part 5
                vizState.description = "Q24-26: GRAPH BFS/DFS TRAVERSAL";
              }
            }
            break;
          }
        }
      }
    } else if (currentScreen == VISUALIZER) {
      int pid = vizState.questionId / 100;
      int qid = vizState.questionId % 100;

      if (pid == 3)
        drawTreeVisualizer(500, 200, 0, 150);
      else if (pid == 4)
        drawGraphVisualizer(dt);
      else if (pid == 1)
        drawStackQueueVisualizer(dt); // Part 2
      else if (qid == 4 || qid == 5 || qid == 6 || qid == 8 || qid == 10 ||
               pid == 2)
        drawLinkedListVisualizer(dt);
      else
        drawArrayVisualizer(dt);

      Button prevBtn("BACK TO PART MENU", 250, 640, 500, 50);
      prevBtn.update(dt);
      prevBtn.render();
      if (mouseJustClicked && prevBtn.isHovered) {
        mouseJustClicked = false;
        currentScreen = lastScreen;
      }

      Button backBtn("BACK TO HOME", 250, 710, 500, 50);
      backBtn.update(dt);
      backBtn.render();
      if (mouseJustClicked && backBtn.isHovered) {
        mouseJustClicked = false;
        currentScreen = MAIN_MENU;
      }

      vizState.timer += dt;
      if (vizState.timer > 3.0f) { // 3 seconds per step for teacher mode
        vizState.timer = 0;
        if (pid == 0) {
          if (qid == 1) {
            int last = vizState.data.back();
            vizState.description = "TEACHER: 'Let's take the last element " +
                                   to_string(last) +
                                   " and shift it to the front...'";
            for (int i = vizState.data.size() - 1; i > 0; --i)
              vizState.data[i] = vizState.data[i - 1];
            vizState.data[0] = last;
          } else if (qid == 2) {
            bool swapped = false;
            for (int i = 0; i < (int)vizState.data.size() - 1; ++i) {
              if (vizState.data[i] > 0 && vizState.data[i + 1] < 0) {
                vizState.description = "TEACHER: 'Moving negative " +
                                       to_string(vizState.data[i + 1]) +
                                       " before positive " +
                                       to_string(vizState.data[i]) + "...'";
                swap(vizState.data[i], vizState.data[i + 1]);
                swapped = true;
                break;
              }
            }
            if (!swapped)
              vizState.description = "TEACHER: 'Array is now rearranged!'";
          } else if (qid == 3) { // Hospital Queue
            bool swapped = false;
            for (int i = 0; i < (int)vizState.data.size() - 1; ++i) {
              if (vizState.data[i] > vizState.data[i + 1]) {
                vizState.description =
                    "TEACHER: 'Patient " + to_string(vizState.data[i + 1]) +
                    " has higher priority than " + to_string(vizState.data[i]) +
                    ". Moving them up!'";
                swap(vizState.data[i], vizState.data[i + 1]);
                swapped = true;
                break;
              }
            }
            if (!swapped)
              vizState.description = "TEACHER: 'All patients prioritized!'";
          } else if (qid == 4) { // Palindrome
            int n = vizState.data.size();
            if (vizState.currentStep < n / 2) {
              int left = vizState.data[vizState.currentStep];
              int right = vizState.data[n - 1 - vizState.currentStep];
              if (left == right) {
                vizState.description = "TEACHER: 'Step " +
                                       to_string(vizState.currentStep + 1) +
                                       ": " + to_string(left) + " matches " +
                                       to_string(right) + ". Good!'";
                vizState.currentStep++;
              } else {
                vizState.description = "TEACHER: 'Wait! " + to_string(left) +
                                       " doesn't match " + to_string(right) +
                                       ". NOT a palindrome.'";
              }
            } else {
              vizState.description =
                  "TEACHER: 'Full check complete. It IS a palindrome!'";
            }
          } else if (qid == 5) { // Merge Sorted
            vizState.description =
                "TEACHER: 'Merging two pointers into a new result list...'";
            sort(vizState.data.begin(), vizState.data.end());
          } else if (qid == 6) { // Cycle Detection
            vizState.currentStep =
                (vizState.currentStep + 1) % vizState.data.size();
            vizState.description =
                "TEACHER: 'Pointer moving... slow at " +
                to_string(vizState.currentStep) + ", fast at " +
                to_string((vizState.currentStep * 2) % vizState.data.size()) +
                "'";
          } else if (qid == 7) {
            for (int i = 0; i < (int)vizState.data.size() - 1; ++i) {
              if (vizState.data[i] == 0 && vizState.data[i + 1] == 0) {
                vizState.data.erase(vizState.data.begin() + i);
                vizState.data.erase(vizState.data.begin() + i);
                vizState.description = "TEACHER: 'Found consecutive 0s! "
                                       "Erasing them from memory...'";
                break;
              }
            }
          } else if (qid == 8) { // Delete Node
            if (!vizState.data.empty()) {
              int val = vizState.data[0];
              vizState.description = "TEACHER: 'Deleting node " +
                                     to_string(val) +
                                     " by skipping over it...'";
              vizState.data.erase(vizState.data.begin());
            } else {
              vizState.description = "TEACHER: 'List is now empty!'";
            }
          } else if (qid == 9) { // Deque
            int newVal = rand() % 100;
            vizState.data.push_back(newVal);
            vizState.description = "TEACHER: 'Inserting " + to_string(newVal) +
                                   " at the REAR of the Deque...'";
            if (vizState.data.size() > 5)
              vizState.data.erase(vizState.data.begin());
          } else if (qid == 10) { // Merge Sort LL
            vizState.description = "TEACHER: 'Splitting list into halves... "
                                   "then merging them back sorted!'";
            sort(vizState.data.begin(), vizState.data.end());
          }
        } else if (pid == 1) {
          if (qid == 1) {
            sort(vizState.data.begin(), vizState.data.end());
            vizState.description =
                "TEACHER: 'Recursively sorting the stack elements...'";
          }
        } else if (pid == 3 || pid == 4) {
          vizState.currentStep =
              (vizState.currentStep + 1) %
              (vizState.data.size() > 0 ? vizState.data.size() : 4);
          vizState.description = "TEACHER: 'Observing node # " +
                                 to_string(vizState.currentStep) + "...'";
        }
      }
    }
    mouseJustClicked = false; // "One-shot" reset for EVERY frame
    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glfwTerminate();
  return 0;
}
