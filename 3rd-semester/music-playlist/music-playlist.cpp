#include<iostream>
#include<string>
#include<limits>

using namespace std;

void clearBuffer(){
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int getInteger(const string prompt){
    int input;

    while(true){
        cout << prompt;
        // incase of any string or other data type input
        if(!(cin >> input)){
            cin.clear();
            clearBuffer();
            cout << "Invalid Input! Please enter a numeric value.\n";
        }else{
            clearBuffer();
            return input;
        }
    }
}

string getString(const string prompt){
    string input;

    while(true){
        cout << prompt;
        getline(cin, input);
        // if input is empty space
        if(input.empty()){
            cout << "Input cannot be empty! Try again: \n";
            continue;
        }

        return input;
    }
}

struct Song{
    int id;
    string title;
    Song* nextSong;
    Song* prevSong;

    Song(int songId = 0, string songTitle = ""): id(songId), title(songTitle){
        nextSong = nullptr;
        prevSong = nullptr;
    }
};

class Playlist{
    private: 
        Song* head;
        Song* tail;
        Song* delSong;
        int delPos;
        int count;

        bool isEmpty(){
            return head == nullptr;
        }

        bool songExists(int id){
            Song* current = head;
            while(current != nullptr){
                if(current->id == id){
                    return true;
                }
                current = current->nextSong;
            }

            return false;
        }
        
    public:
        Playlist() {
            head = nullptr;
            tail = nullptr;
            delSong = nullptr;
            count = 0;
            delPos = 0;
        }

        ~Playlist(){
            Song* current = head;
            while(current != nullptr){
                Song* temp = current;
                current = current->nextSong;
                delete temp;
            }
            delete delSong;
        }

        void display(bool reverse = false){
            if(isEmpty()){
                cout << "Playlist is empty, nothing to display\n";
                return;
            }
            
            if(!reverse){
                // forward loop
                cout << "\n----- Playlist in forward order -----\n";
                for(Song* current = head; current != nullptr; current=current->nextSong){
                    cout << "[ Id: " << current->id << ", title: " << current->title << " ]\n";
                }
            }else{
                // reverse loop
                cout << "\n----- Playlist in reverse order -----\n";
                for(Song* current = tail; current != nullptr; current=current->prevSong){
                    cout << "[ Id: " << current->id << ", title: " << current->title << " ]\n";
                }
            }
        }

        void addSong(int id, string title){
            if(songExists(id)){
                cout << "\nA Song with id " << id << " already exists\n";
                return;
            }

            Song* newSong = new Song(id, title);
            // string

            if(isEmpty()){
                head = newSong;
                tail = newSong;
            }else{
                tail->nextSong = newSong;
                newSong->prevSong = tail; 
                tail = newSong;
            }

            count++;
            cout << "Added: [ Id: " << id << ", title: " << title << " ]\n";
        }

        void deleteSong(int id){
            if(isEmpty()){
                cout << "Playlist is empty, nothing to delete!\n";
                return;
            }

            Song* current = head;
            int position = 1;
            while(current != nullptr && current->id != id){
                current = current->nextSong;
                position++;
            }

            if(current == nullptr){
                cout << "Cannot delete! Song with id " << id << " does not exist.\n";
                return;
            }

            if(current == head && current==tail){
                head = nullptr;
                tail = nullptr;
            }else if(current == head){
                head = current->nextSong;
                head->prevSong = nullptr;
            }else if(current == tail){
                tail = current->prevSong;
                tail->nextSong = nullptr;
            }else{
                current->prevSong->nextSong = current->nextSong;
                current->nextSong->prevSong = current->prevSong;
            }


            current->prevSong = nullptr;
            current->nextSong = nullptr;
            
            delete delSong;
            delSong = current;
            delPos = position;
            count--;

            cout << "Deleted: [ Id: " << current->id << ", title: " << current->title << " ]\n";
        }

        void restoreSong(){
            if(delSong == nullptr){
                cout << "No song has been deleted yet\n";
                return;
            }

            if(delPos > count + 1){
                cout << "Cannot Restore! The position of the last deleted song is no longer valid.\n";
                return;
            }

            if(songExists(delSong->id)){
                cout << "Cannot Restore! A new song with the id " << delSong->id << " exists now.\n";
                return;
            }

            Song* toRestore = delSong;

            if(head == nullptr){
                head = toRestore;
                tail = toRestore;
            }else if(delPos == 1){
                toRestore->nextSong = head;
                head->prevSong = toRestore;
                head = toRestore;
            }else if(delPos == count + 1){
                toRestore->prevSong = tail;
                tail->nextSong = toRestore;
                tail = toRestore;
            }else{
                Song* current = head;
                for(int i = 1; i < delPos; i++){
                    current = current->nextSong;
                }

                toRestore->prevSong = current->prevSong;
                toRestore->nextSong = current;

                current->prevSong->nextSong = toRestore;
                current->prevSong = toRestore;
            }

            delSong = nullptr;
            delPos = 0;
            count++;

            cout << "Restored: [ Id: " << toRestore->id << ", title: " << toRestore->title << " ]\n";
        }
};

void displayMenu(){
    cout << "\n------ Smart Music Playlist Menu ------\n";
    cout << "1. Add a new song\n";
    cout << "2. Display playlist in forward\n";
    cout << "3. Display playlist in reverse\n";
    cout << "4. Delete song by ID\n";
    cout << "5. Restore recent deleted song\n";
    cout << "6. Exit\n";
};

int main(){
    Playlist playlist;
    int choice = -1;

    displayMenu();

    while(choice != 6){
        choice = getInteger("Enter your choice: ");

        switch(choice){
            case 1: {
                int id = getInteger("Enter song ID: ");
                string title = getString("Enter song title: ");
                playlist.addSong(id, title);
                break;
            }
            case 2: 
                playlist.display();
                break;
            case 3: 
                playlist.display(true);
                break;
            case 4:{
                int id = getInteger("Enter a song ID to delete: ");
                playlist.deleteSong(id);
                break;
            }
            case 5:
                playlist.restoreSong();
                break;
            case 6: 
                cout << "Closing Playlist!";
                break;
            default: 
                cout << "Invalid choice. Please enter a number between 1-6\n";
                break;
        } 
    }
    
    return 0;
};