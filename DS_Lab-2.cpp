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



