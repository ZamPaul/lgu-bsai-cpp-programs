#include<iostream>
#include<string>
#include<limits>

using namespace std;

struct Song{
    string title;
    string artist;
    double duration;
    Song* next;

    Song(string t, string a, double d) : title(t), artist(a), duration(d){
        next = nullptr;
    }
};

class Playlist{
    private:   
        Song* firstSong;
        int length;

    public:
        Playlist(){
            length = 0;
            firstSong = nullptr;
            cout << "Playlist initialised with no songs.\n";
        }

        ~Playlist(){
            Song* current = firstSong;
            while(current != nullptr){
                Song* temp = current;
                current = current->next;
                delete temp;
            }
        }

        void addSongAtStart(string t, string a, double d){
            Song* newSong = new Song(t, a, d);
            newSong->next = firstSong;
            firstSong = newSong;
            length++;
        }

        void addSongAtEnd(string t, string a, double d){
            if(firstSong == nullptr){
                addSongAtStart(t, a, d);
                cout << "Playlist was empty, song added at the beginning of the playlist.\n";
                return;
            }

            Song* newSong = new Song(t, a, d);
            Song* lastSong = firstSong;

            while(lastSong->next != nullptr){
                lastSong = lastSong->next;
            }

            lastSong->next = newSong;
            length++;
        }

        void addSongAtPos(string t, string a, double d, int pos){
            if(pos < 1 || pos > length + 1){
                cout << "Enter a valid position.\n";
                return;
            }   

            if(firstSong == nullptr || pos == 1){
                addSongAtStart(t, a, d);
                return;
            }

            Song* newSong = new Song(t, a, d); 
            Song* current = firstSong;

            int i = 1;
            while(i<pos-1){
                current = current->next;
                i++;
            }

            Song* temp = current->next;
            current->next = newSong;
            newSong->next = temp;

            length++;
        }

        void deleteSong(string t){
            if(firstSong == nullptr){
                cout << "Playlist is empty! Nothing to delete.\n";
                return;
            }

            Song* current = firstSong;

            if(current->title == t){
                firstSong = firstSong->next;
                delete current;
                cout << t << " deleted.\n";
                length--;
                return;
            }

            while(current->next != nullptr && current->next->title != t){
                current = current->next;
            }

            if(current->next == nullptr){
                cout << "No song found with this title.\n";
                return;
            }

            Song* temp = current->next;
            current->next = current->next->next;
            delete temp;
            cout << t << " deleted.\n";

            length--;
        }

        void reversePlaylist(){
            Song* current = firstSong;
            Song* prev = nullptr;

            while(current != nullptr){
                Song* temp = current->next;
                current->next = prev;
                prev = current;
                current = temp;
            }

            firstSong = prev;

            cout << "\nPlaylist reversed.\n";
        }

        void findMiddleSong(){
            if(length == 0){
                cout << "Playlist is empty!\n";
                return;
            }
            
            int mid = length / 2 + 1; 
            int i = 1;

            Song* current = firstSong;

            while(i < mid){
                current = current->next;
                i++;
            }

            cout << "[ " << "Middle song: " << current->title << " by " << current->artist << " | " << current->duration << " mins" << " ]\n";
        }

        void displayPlaylist(){
            Song* current = firstSong;

            if(length == 0){
                cout << "Playlist is empty. Nothing to display!\n";
                return;
            }

            int i = 1;
            while(current != nullptr){
                cout << "[ " << i << ": " << current->title << " by " << current->artist << " | " << current->duration << " mins" << " ]\n";
                current = current->next;
                i++;
            }
        }
};

int main(){
    Playlist playlist;

    playlist.addSongAtEnd("Borderline", "Tame Impala", 5.5);
    playlist.addSongAtPos("Heavenly", "Micheal Jackson", 4.5, 2);
    playlist.addSongAtEnd("Denver", "Jack Harlow", 2.3);
    playlist.addSongAtEnd("Winning speech", "Aujla", 2.3);
    playlist.addSongAtEnd("National treasures", "Drake", 3);
    playlist.addSongAtEnd("Winning speech", "Aujla", 2.3);
    playlist.addSongAtEnd("Winning speech", "Aujla", 2.3);
    playlist.displayPlaylist();

    playlist.reversePlaylist();
    playlist.displayPlaylist();

    playlist.findMiddleSong();

    return 0;
}