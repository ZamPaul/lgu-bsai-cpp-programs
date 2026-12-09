#include<iostream>
#include<string>
#include<limits>

using namespace std;

const int DAYS = 30; 
int sales[DAYS];

void clearBuffer(){
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int getSales(int day){
    int input;

    while(true){
        cout << "Enter sales for day " << day << ": ";
        
        if(!(cin >> input)){
            cin.clear();
            clearBuffer();
            cout << "Invalid input! Enter a numeric value.\n";
        }else if(input < 0){
            cin.clear();
            clearBuffer();
            cout << "Invalid! Enter a positive sales value.\n";
        }else{
            clearBuffer();
            return input;
        }
    }
}

void readSales(){
    cout << "\n------- Input Sales for " << DAYS << " days: -------\n";
    for(int i=0; i<DAYS; i++){
        sales[i] = getSales(i+1);
    }
};

void displaySales(){
    cout << "------- Sales for " << DAYS << " days: -------\n";
    cout << "[ ";
    for(int val: sales){
        cout << val << " ";
    }
    cout << "]\n";
}

void evaluatehighLow(){
    int highest = -9999, hDay = -1;
    int lowest = 9999, lDay = -1;
    for(int i=0; i<DAYS; i++){
        if(sales[i] < lowest){
            lowest = sales[i];
            lDay = i+1;
        }
        if(sales[i] > highest){
            highest = sales[i];
            hDay = i+1;
        }
    }

    cout << "Highest sale: " << highest << " on day " << hDay << endl;
    cout << "Lowest sale: " << lowest << " on day " << lDay << endl;
} 

void avgCount(){
    int count = 0;
    double total = 0, avg;

    for(int val: sales) total += val;
    avg = total / DAYS;

    for(int val: sales) if(val > avg) count++;

    cout << "Total sales: " << total << endl;
    cout << "Average sales: " << avg << endl;
    cout << "Days above average: " << count << endl;
}

void evaluateGrowthStreak(){
    int bestStreak = 1, bestStart = 1, bestEnd = 1;
    int streak = 1, start = 1, end = 1;
    for(int i=1; i<DAYS; i++){
        if(sales[i] > sales[i-1]){
            streak++;
            end = i+1;
        }else{
            streak = 1;
            start = i+1;
            end = i+1;
        }

        if(streak > bestStreak){
            bestStreak = streak;
            bestStart = start;
            bestEnd = i+1;
        }
    }

    cout << "Longest growth streak: " << "Day " << bestStart << " to day " << bestEnd << " length(" << bestStreak << ")" << endl;
}

void shiftReport(){
    int k;
    cout << "\nEnter k (left rotation positions): ";
    cin >> k;

    int copy[k];
    for(int i=0; i<k; i++) copy[i] = sales[i];

    for(int j=0; j<DAYS-k; j++) sales[j] = sales[j+k];
    
    for(int x=0; x<k; x++) sales[DAYS-k+x] = copy[x];
}

int main(){
    readSales();
    displaySales();
    evaluatehighLow();
    avgCount();
    evaluateGrowthStreak();
    shiftReport();

    cout << "After array rotation: " << endl;
    displaySales();

    return 0;
}