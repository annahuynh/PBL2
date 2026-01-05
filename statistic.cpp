#include <iostream>
#include <fstream>
#include <string>
#include <sstream>


using namespace std;


const int cap= 10;


struct DailyStat {
    string date;
    long long total_income = 0;
};


DailyStat* daily_stats = nullptr;
int current_size = 0;            
int capacity = 0;                 


void push_stat(const DailyStat& new_stat) {
   
    if (daily_stats == nullptr) {
        capacity = cap;
        daily_stats = new DailyStat[capacity];
    } else if (current_size >= capacity) {
      
        capacity *= 2;
        DailyStat* new_array = new DailyStat[capacity];

        for (int i = 0; i < current_size; ++i) {
            new_array[i] = daily_stats[i];
        }

      
        delete[] daily_stats;
        daily_stats = new_array;
    }

   
    daily_stats[current_size] = new_stat;
    current_size++;
}


int find_date_index(const string& date_to_find) {
    for (int i = 0; i < current_size; ++i) {
        if (daily_stats[i].date == date_to_find) {
            return i;
        }
    }
    return -1;
}


void income_statistic() {
  
    if (daily_stats != nullptr) {
        delete[] daily_stats;
        daily_stats = nullptr;
        current_size = 0;
        capacity = 0;
    }

    const string filename = "statistic.txt"; 
    ifstream file(filename);

    if (!file.is_open()) {
        cerr << "Cannot open " << filename << ". check pls." << endl;
        return;
    }


    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        long long price;
        string date;
        
        if (ss >> price >> date) {
           
            int index = find_date_index(date);
            
            if (index != -1) {
              
                daily_stats[index].total_income += price;
            } else {
                DailyStat new_stat;
                new_stat.date = date;
                new_stat.total_income = price;
                push_stat(new_stat); 
            }
        }
    }

    file.close();

   
    cout << "--- Report---" << endl;
    
    if (current_size == 0) {
        cout << "no data." << endl;
      
        delete[] daily_stats; 
        return;
    }

  
    for (int i = 0; i < current_size; ++i) {
        cout << "Day " << daily_stats[i].date << ": " 
             << "Total= " << daily_stats[i].total_income << " VND" << endl;
    }

   


    delete[] daily_stats;
    daily_stats = nullptr; 
    current_size = 0;
    capacity = 0;
}

int main() {
    income_statistic();
    system("pause");
}