#include <iostream>
#include <string>
using namespace std;
 
// One song in the playlist
struct Node {
    int id;
    string title;
    Node* next;
    Node* prev;
 
    Node(int songId, string songTitle) {
        id = songId;
        title = songTitle;
        next = NULL;
        prev = NULL;
    }
};
 
class Playlist {
private:
    Node* head;
    Node* tail;
    int count;
 
    // details of the most recently deleted song
    bool hasDeleted;
    int deletedId;
    string deletedTitle;
    int deletedPos;
 
public:
    Playlist() {
        head = NULL;
        tail = NULL;
        count = 0;
        hasDeleted = false;
        deletedId = 0;
        deletedPos = 0;
    }
 
    ~Playlist() {
        Node* current = head;
        while (current != NULL) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }
    }
 
    bool idExists(int id) {
        Node* current = head;
        while (current != NULL) {
            if (current->id == id) {
                return true;
            }
            current = current->next;
        }
        return false;
    }
 
    // Task 1: add a song at the end
    void addSong(int id, string title) {
        if (idExists(id)) {
            cout << "A song with ID " << id << " already exists.\n";
            return;
        }
 
        Node* newNode = new Node(id, title);
 
        if (head == NULL) {
            // empty playlist, new song is both first and last
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        count++;
        cout << "Added: [" << id << " | " << title << "]\n";
    }
 
    // Task 2: display from first to last
    void displayForward() {
        if (head == NULL) {
            cout << "The playlist is empty.\n";
            return;
        }
 
        cout << "Playlist (first to last):\n";
        Node* current = head;
        while (current != NULL) {
            cout << "  [" << current->id << " | " << current->title << "]\n";
            current = current->next;
        }
    }
 
    // Task 3: display from last to first using prev pointers
    void displayReverse() {
        if (tail == NULL) {
            cout << "The playlist is empty.\n";
            return;
        }
 
        cout << "Playlist (last to first):\n";
        Node* current = tail;
        while (current != NULL) {
            cout << "  [" << current->id << " | " << current->title << "]\n";
            current = current->prev;
        }
    }
 
    // Task 4: delete a song by its ID
    void deleteSong(int id) {
        if (head == NULL) {
            cout << "Cannot delete, the playlist is empty.\n";
            return;
        }
 
        // search for the song and remember its position
        Node* current = head;
        int position = 1;
        while (current != NULL && current->id != id) {
            current = current->next;
            position++;
        }
 
        if (current == NULL) {
            cout << "Song with ID " << id << " was not found.\n";
            return;
        }
 
        // save details so the song can be restored later
        hasDeleted = true;
        deletedId = current->id;
        deletedTitle = current->title;
        deletedPos = position;
 
        if (current == head && current == tail) {
            // only one song in the playlist
            head = NULL;
            tail = NULL;
        } else if (current == head) {
            // first song
            head = current->next;
            head->prev = NULL;
        } else if (current == tail) {
            // last song
            tail = current->prev;
            tail->next = NULL;
        } else {
            // middle song: connect the two neighbours to each other
            current->prev->next = current->next;
            current->next->prev = current->prev;
        }
 
        cout << "Deleted: [" << deletedId << " | " << deletedTitle << "]\n";
        delete current;
        count--;
    }
 
    // Challenge: restore the most recently deleted song
    void restoreSong() {
        if (!hasDeleted) {
            cout << "No deleted song to restore.\n";
            return;
        }
 
        // the old position is only valid if it is between 1 and count + 1
        if (deletedPos > count + 1) {
            cout << "The original position " << deletedPos
                 << " is no longer valid, cannot restore.\n";
            return;
        }
 
        if (idExists(deletedId)) {
            cout << "A song with ID " << deletedId
                 << " already exists, cannot restore.\n";
            return;
        }
 
        Node* newNode = new Node(deletedId, deletedTitle);
 
        if (head == NULL) {
            head = newNode;
            tail = newNode;
        } else if (deletedPos == 1) {
            // put it back at the front
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        } else if (deletedPos == count + 1) {
            // put it back at the end
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        } else {
            // walk to the song that currently sits at that position
            Node* after = head;
            for (int i = 1; i < deletedPos; i++) {
                after = after->next;
            }
            Node* before = after->prev;
 
            newNode->next = after;
            newNode->prev = before;
            before->next = newNode;
            after->prev = newNode;
        }
 
        count++;
        cout << "Restored: [" << deletedId << " | " << deletedTitle
             << "] at position " << deletedPos << "\n";
        hasDeleted = false;
    }
};
 
void showMenu() {
    cout << "\n===== Smart Music Playlist Manager =====\n";
    cout << "1. Add a song\n";
    cout << "2. Display playlist\n";
    cout << "3. Display playlist in reverse\n";
    cout << "4. Delete a song by ID\n";
    cout << "5. Restore last deleted song\n";
    cout << "6. Exit\n";
    cout << "Enter your choice: ";
}
 
int main() {
    Playlist playlist;
    int choice;
 
    do {
        showMenu();
        cin >> choice;
 
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please enter a number from the menu.\n";
            choice = 0;
            continue;
        }
 
        if (choice == 1) {
            int id;
            string title;
            cout << "Enter song ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter song title: ";
            getline(cin, title);
            playlist.addSong(id, title);
        } else if (choice == 2) {
            playlist.displayForward();
        } else if (choice == 3) {
            playlist.displayReverse();
        } else if (choice == 4) {
            int id;
            cout << "Enter the ID of the song to delete: ";
            cin >> id;
            playlist.deleteSong(id);
        } else if (choice == 5) {
            playlist.restoreSong();
        } else if (choice == 6) {
            cout << "Goodbye!\n";
        } else {
            cout << "Invalid choice, try again.\n";
        }
    } while (choice != 6);
 
    return 0;
}
 
