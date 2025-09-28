#include <iostream>
#include <vector>
using namespace std;


struct User {
    string username;
    string password; 
    vector<string> permissions;
    User* next;
    
    User(const string& u, const string& p, const vector<string>& perms = {"view"}) {
        username = u;
        password = p;
        permissions = perms;
        next = nullptr;
    }
};

bool insertUser(User*& head, const string& username, const string& password, const vector<string>& perms);
User* findUser(User* head, const string& username);
bool authenticate(User* head, const string& username, const string& password);
bool authorize(User*head, const string& username, const string& action);

int main() {
     
    User* head = nullptr;

    insertUser(head, "alice", "123", {"view", "edit"});
    insertUser(head, "bob", "456", {"view"});
    insertUser(head, "charlie", "789", {"view", "edit", "create", "delete"}); 

    cout << boolalpha;
    
    cout << "Alice edit:" << authorize(head, "alice", "edit") << boolalpha <<"\n";     
    cout <<  "Bob edit: " << authorize(head, "bob", "edit") << boolalpha <<"\n";       
    cout << "Charlie delete: " << authorize(head, "charlie", "delete") << boolalpha << "\n"; 
   

    return 0;
}


bool insertUser(User*& head, const string& username, const string& password, const vector<string>& perms) {  
    
     if(head == nullptr) {
         head = new User(username, password, perms);
        return true;
     }

        User* current = head;

           while(current) {
            
              if(current->username == username) {
                  return false;
             }

                if(current->next == nullptr) {
                  current->next = new User(username, password, perms);
                    return true;
            }
             current = current->next;
          
       }
 
    return false;
}


User* findUser(User* head, const string& username) { 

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

          for(int i = 0; i < user->permissions.size(); i++) {
            if(user->permissions[i] == action) {
                return true;
            }
          }

    return false;

}



