// =====================================================================
//                     LIBRARY MANAGEMENT SYSTEM
// =====================================================================
// Language  : C++
// Subject   : Data Structures & Algorithms 1
//
// What we're using:
//   - Linked List  (stores books in insertion order)
//   - Binary Search Tree  (keeps books sorted by ID for fast search)
//   - Dynamic Memory Allocation  (new / delete)
//   - Classes & Objects
//   - Recursion  (BST insert, search, delete, destructor)
//   - Switch Case / Menu
// =====================================================================

#include <iostream>
#include <string>
using namespace std;

// =====================================================================
// BOOK CLASS
// keeping fields private because that's proper OOP —
// nobody should mess with a book's data directly
// =====================================================================

class Book
{
private:
    int id;
    string title;
    string author;
    bool issued;

public:
    Book()
    {
        id     = 0;
        title  = "";
        author = "";
        issued = false;
    }

    Book(int i, string t, string a)
    {
        id     = i;
        title  = t;
        author = a;
        issued = false;
    }

    // getters — read-only access from outside
    int    getId()     { return id;     }
    string getTitle()  { return title;  }
    string getAuthor() { return author; }
    bool   isIssued()  { return issued; }

    // only the library should be flipping this flag
    void setIssued(bool val) { issued = val; }

    void display()
    {
        cout << "\n  Book ID  : " << id;
        cout << "\n  Title    : " << title;
        cout << "\n  Author   : " << author;
        cout << "\n  Status   : " << (issued ? "Issued" : "Available");
        cout << endl;
    }
};

// =====================================================================
// LINKED LIST NODE
// just a wrapper — holds the book and a pointer to the next node
// =====================================================================

class ListNode
{
public:
    Book     data;
    ListNode* next;

    ListNode(Book b)
    {
        data = b;
        next = NULL;
    }
};

// =====================================================================
// BST NODE
// same book, different structure — left child has smaller ID,
// right child has larger ID
// =====================================================================

class TreeNode
{
public:
    Book      data;
    TreeNode* left;
    TreeNode* right;

    TreeNode(Book b)
    {
        data  = b;
        left  = NULL;
        right = NULL;
    }
};

// =====================================================================
// LIBRARY CLASS
// this owns both data structures and all the operations
// the linked list is for ordered storage and display
// the BST is for fast search and sorted display
// =====================================================================

class Library
{
private:
    ListNode* head;   // front of linked list
    TreeNode* root;   // root of BST

    // ------------------------------------------------------------------
    // BST HELPER: INSERT
    // standard recursive insert — smaller IDs go left, larger go right
    // ------------------------------------------------------------------
    TreeNode* bstInsert(TreeNode* node, Book b)
    {
        if (node == NULL)
            return new TreeNode(b);

        if (b.getId() < node->data.getId())
            node->left = bstInsert(node->left, b);
        else if (b.getId() > node->data.getId())
            node->right = bstInsert(node->right, b);
        // if equal, we just skip (duplicate IDs blocked at input level)

        return node;
    }

    // ------------------------------------------------------------------
    // BST HELPER: SEARCH
    // O(log n) average case — much faster than linear scan
    // goes left if target is smaller, right if larger
    // ------------------------------------------------------------------
    TreeNode* bstSearch(TreeNode* node, int id)
    {
        if (node == NULL)
            return NULL;   // not found

        if (id == node->data.getId())
            return node;   // found it

        if (id < node->data.getId())
            return bstSearch(node->left, id);
        else
            return bstSearch(node->right, id);
    }

    // ------------------------------------------------------------------
    // BST HELPER: FIND MINIMUM NODE
    // used during BST delete — we need the inorder successor
    // just keep going left until there's nothing left
    // ------------------------------------------------------------------
    TreeNode* findMin(TreeNode* node)
    {
        while (node->left != NULL)
            node = node->left;
        return node;
    }

    // ------------------------------------------------------------------
    // BST HELPER: DELETE NODE
    // three cases:
    //   1. node has no children   -> just delete it
    //   2. node has one child     -> replace with that child
    //   3. node has two children  -> replace with inorder successor
    // ------------------------------------------------------------------
    TreeNode* bstDelete(TreeNode* node, int id)
    {
        if (node == NULL)
            return NULL;

        if (id < node->data.getId())
        {
            node->left = bstDelete(node->left, id);
        }
        else if (id > node->data.getId())
        {
            node->right = bstDelete(node->right, id);
        }
        else
        {
            // found the node to delete

            if (node->left == NULL && node->right == NULL)
            {
                // case 1: leaf node, just remove it
                delete node;
                return NULL;
            }
            else if (node->left == NULL)
            {
                // case 2a: only right child
                TreeNode* temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == NULL)
            {
                // case 2b: only left child
                TreeNode* temp = node->left;
                delete node;
                return temp;
            }
            else
            {
                // case 3: two children
                // find the smallest node in the right subtree (inorder successor)
                TreeNode* successor = findMin(node->right);
                node->data = successor->data;
                // now delete that successor from the right subtree
                node->right = bstDelete(node->right, successor->data.getId());
            }
        }

        return node;
    }

    // ------------------------------------------------------------------
    // BST HELPER: INORDER TRAVERSAL
    // left -> root -> right gives us books in ascending ID order
    // ------------------------------------------------------------------
    void inorder(TreeNode* node)
    {
        if (node == NULL)
            return;

        inorder(node->left);
        cout << "\n---------------------------";
        node->data.display();
        inorder(node->right);
    }

    // ------------------------------------------------------------------
    // DESTRUCTOR HELPERS
    // we need to free every node we ever allocated with 'new'
    // using post-order traversal for the tree (children before parent)
    // ------------------------------------------------------------------
    void destroyTree(TreeNode* node)
    {
        if (node == NULL)
            return;

        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

    void destroyList(ListNode* node)
    {
        while (node != NULL)
        {
            ListNode* temp = node;
            node = node->next;
            delete temp;
        }
    }

    // ------------------------------------------------------------------
    // DUPLICATE ID CHECK
    // before adding, we make sure no book with this ID already exists
    // using BST search since we already have it
    // ------------------------------------------------------------------
    bool idExists(int id)
    {
        return bstSearch(root, id) != NULL;
    }

public:

    Library()
    {
        head = NULL;
        root = NULL;
    }

    // destructor — cleans up all dynamically allocated memory
    ~Library()
    {
        destroyList(head);
        destroyTree(root);
    }

    // ------------------------------------------------------------------
    // ADD BOOK
    // inserts into linked list (end) and BST simultaneously
    // ------------------------------------------------------------------
    void addBook()
    {
        int id;
        string title, author;

        cout << "\nEnter Book ID   : ";
        cin >> id;

        if (id <= 0)
        {
            cout << "Error: ID must be a positive number.\n";
            return;
        }

        if (idExists(id))
        {
            cout << "Error: A book with this ID already exists.\n";
            return;
        }

        cin.ignore();

        cout << "Enter Title     : ";
        getline(cin, title);

        if (title.empty())
        {
            cout << "Error: Title cannot be empty.\n";
            return;
        }

        cout << "Enter Author    : ";
        getline(cin, author);

        if (author.empty())
        {
            cout << "Error: Author cannot be empty.\n";
            return;
        }

        Book newBook(id, title, author);

        // add to end of linked list
        ListNode* newNode = new ListNode(newBook);

        if (head == NULL)
        {
            head = newNode;
        }
        else
        {
            ListNode* temp = head;
            while (temp->next != NULL)
                temp = temp->next;
            temp->next = newNode;
        }

        // add to BST
        root = bstInsert(root, newBook);

        cout << "\nBook added successfully!\n";
    }

    // ------------------------------------------------------------------
    // DISPLAY ALL BOOKS (linked list order — insertion order)
    // ------------------------------------------------------------------
    void displayBooks()
    {
        if (head == NULL)
        {
            cout << "\nNo books in the library.\n";
            return;
        }

        cout << "\n========== ALL BOOKS ==========\n";

        ListNode* temp = head;
        while (temp != NULL)
        {
            cout << "\n---------------------------";
            temp->data.display();
            temp = temp->next;
        }
    }

    // ------------------------------------------------------------------
    // SEARCH BOOK (using BST — O(log n))
    // this is why we built the BST in the first place
    // ------------------------------------------------------------------
    void searchBook()
    {
        int id;
        cout << "\nEnter Book ID to search: ";
        cin >> id;

        TreeNode* result = bstSearch(root, id);

        if (result == NULL)
        {
            cout << "\nBook not found.\n";
        }
        else
        {
            cout << "\nBook found!\n";
            cout << "---------------------------";
            result->data.display();
        }
    }

    // ------------------------------------------------------------------
    // ISSUE BOOK
    // finds in BST (fast), then updates the flag
    // ------------------------------------------------------------------
    void issueBook()
    {
        int id;
        cout << "\nEnter Book ID to issue: ";
        cin >> id;

        // use BST search to find it quickly
        TreeNode* result = bstSearch(root, id);

        if (result == NULL)
        {
            cout << "\nBook not found.\n";
            return;
        }

        if (result->data.isIssued())
        {
            cout << "\nThis book is already issued.\n";
            return;
        }

        // update in BST node
        result->data.setIssued(true);

        // also update in linked list (both structures hold the same data,
        // so we need to sync — a tradeoff of maintaining two structures)
        ListNode* temp = head;
        while (temp != NULL)
        {
            if (temp->data.getId() == id)
            {
                temp->data.setIssued(true);
                break;
            }
            temp = temp->next;
        }

        cout << "\nBook issued successfully!\n";
    }

    // ------------------------------------------------------------------
    // RETURN BOOK
    // same approach as issue — find via BST, update both structures
    // ------------------------------------------------------------------
    void returnBook()
    {
        int id;
        cout << "\nEnter Book ID to return: ";
        cin >> id;

        TreeNode* result = bstSearch(root, id);

        if (result == NULL)
        {
            cout << "\nBook not found.\n";
            return;
        }

        if (!result->data.isIssued())
        {
            cout << "\nThis book was not issued.\n";
            return;
        }

        result->data.setIssued(false);

        ListNode* temp = head;
        while (temp != NULL)
        {
            if (temp->data.getId() == id)
            {
                temp->data.setIssued(false);
                break;
            }
            temp = temp->next;
        }

        cout << "\nBook returned successfully!\n";
    }

    // ------------------------------------------------------------------
    // DELETE BOOK
    // removes from linked list AND BST — both must stay in sync
    // ------------------------------------------------------------------
    void deleteBook()
    {
        int id;
        cout << "\nEnter Book ID to delete: ";
        cin >> id;

        if (bstSearch(root, id) == NULL)
        {
            cout << "\nBook not found.\n";
            return;
        }

        // remove from linked list
        if (head != NULL && head->data.getId() == id)
        {
            ListNode* temp = head;
            head = head->next;
            delete temp;
        }
        else
        {
            ListNode* prev = head;
            ListNode* curr = (head != NULL) ? head->next : NULL;

            while (curr != NULL)
            {
                if (curr->data.getId() == id)
                {
                    prev->next = curr->next;
                    delete curr;
                    break;
                }
                prev = curr;
                curr = curr->next;
            }
        }

        // remove from BST
        root = bstDelete(root, id);

        cout << "\nBook deleted successfully!\n";
    }

    // ------------------------------------------------------------------
    // DISPLAY SORTED BOOKS (BST inorder = ascending by ID)
    // ------------------------------------------------------------------
    void displaySortedBooks()
    {
        if (root == NULL)
        {
            cout << "\nNo books in the library.\n";
            return;
        }

        cout << "\n====== BOOKS SORTED BY ID ======\n";
        inorder(root);
    }
};

// =====================================================================
// MAIN
// =====================================================================

int main()
{
    Library lib;
    int choice;

    do
    {
        cout << "\n\n========================================";
        cout << "\n       LIBRARY MANAGEMENT SYSTEM";
        cout << "\n========================================";
        cout << "\n 1. Add Book";
        cout << "\n 2. Display All Books";
        cout << "\n 3. Search Book (BST)";
        cout << "\n 4. Issue Book";
        cout << "\n 5. Return Book";
        cout << "\n 6. Delete Book";
        cout << "\n 7. Display Sorted Books (BST Inorder)";
        cout << "\n 8. Exit";
        cout << "\n\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1: lib.addBook();           break;
        case 2: lib.displayBooks();      break;
        case 3: lib.searchBook();        break;
        case 4: lib.issueBook();         break;
        case 5: lib.returnBook();        break;
        case 6: lib.deleteBook();        break;
        case 7: lib.displaySortedBooks(); break;
        case 8: cout << "\nGoodbye!\n"; break;
        default: cout << "\nInvalid choice, try again.\n";
        }

    } while (choice != 8);

    return 0;
    // destructor runs here automatically — frees all memory
}
