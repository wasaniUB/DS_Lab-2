#include <iostream>
using namespace std;


struct User {
    string username;
    string password; 
    string role;
    User* next;
    
    User(const string& u, const string& p, const string& r = "viewer") {
        username = u;
        password = p;
        role = r;
        next = nullptr;
    }
};


int main() {
   
    return 0;
}


bool insertUser(User*& head, const string& username, const string& password, const string& role = "viewer") {  
    //RUNTIME: O(n)
    
     if(head == nullptr) {
         head = new User(username, password);
        return true;
     }

        User* current = head;

           while(current) {
            
              if(current->username == username) {
                  return false;
             }

                if(current->next == nullptr) {
                  current->next = new User(username, password, role);
                    return true;
            }
             current = current->next;
         
       }
 
    return false;
}

// Returns pointer to the node with matching username; otherwise nullptr.
User* findUser(User* head, const string& username) { 
    //RUNTIME: O(n)
    User* search = head;


        while(search != nullptr) {
           if(search->username == username) {
               return search;
           }
          search = search->next;
        }


   return nullptr;

}

// Returns true if (username, password) matches an existing node; false otherwise.
bool authenticate(User* head, const string& username, const string& password) {  
    //RUNTIME: O(n)
      User* current = head;

      while(current != nullptr) {
          if(current->username == username && current->password == password) {
            return true;
     }

     current = current->next;
   }

    return false;
}

bool authorize(User*head, const string& username, const string& action) {

     User* user =  findUser(head, username);

         if(!user) {
           return false;
         }

         if(user->role == "admin") {
           return true;
         }

         if(user->role == "editor") {
           return (action == "view" || action == "edit" || action == "create");
         }
      
          if(user->role == "viewer") {
           return (action == "view");
          }

    return false;

}
// Deletes the FIRST node (head) and updates head. No-op if list is empty.
// Return true if a node was deleted, false otherwise.
bool removeFront(User*& head) {
     //RUNTIME: O(1)

    if (head == nullptr) {
        return false;
    }

     else if (head != nullptr) {
           User* temp = head;
           head = head->next;
            delete temp;

            return true;
     }

    return false;
}

// Deletes the node with matching username (first match only).
// Return true if a node was found & deleted; false if not found.
bool removeByUsername(User*& head, const string& username) {
      //RUNTIME: O(n)

    User* previous = head;
    User* current = head->next;

    if(head == nullptr) {
        return false;
    }
   
      if(head->username == username) {
        User* temp = head;
        head = head->next;
        delete temp;

        return true;

      }

      while (current != nullptr) {
        if(current->username == username) {
            previous->next = current->next;
            delete current;

            return true;
        }

       previous = current;
       current = current->next;
      }

    return false;
}

// Deletes ALL nodes and sets head=nullptr. 
void clearList(User*& head) {
      //RUNTIME: O(n)

    if (head == nullptr) {
        cout << "Everything is already gone. Nothing to delete \n";
    }

    while(head != nullptr) {
           User* temp = head;
           head = head->next;
           delete temp;
    }
    head = nullptr;

    cout << "All nodes were deleted. Your list has been cleard.\n";
    
}

// Returns number of nodes.
size_t size(User* head) {
     //RUNTIME: O(n)

    size_t count = 0;

    User* current = head;

        while(current != nullptr) {
             count++;
             current = current->next;
        }

     return count;
    
    return 0;
}

// Prints usernames in order, separated by " -> " then " -> NULL".
// Example: alice -> bob -> charlie -> NULL
void printUsers(User* head) {
     //RUNTIME: O(n)
     
    User* current = head;
    
    cout << "Contents: \n";

        while(current != nullptr) {
            cout << current->username;

            if(current->next != nullptr) {
               cout << " -> ";
          }

        current = current->next;
    }

     cout << " -> NULL \n";
    
}


