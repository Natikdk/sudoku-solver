
#include <iostream>
#include <vector>    
#include <set>       
#include <map>       

using namespace std;

vector<vector<char>>* boardPtr;
int subFinder(int i, int j);
vector<char> subPossibles(int i, int j);
void solver(map<int, set<char>>& possibles); 
void updater(int id, map<int, set<char>>& possibles);
void shuffler (vector<int>,  map<int, set<char>>& possibles);
void implement (map<int, char> guessed,  map<int, set<char>>& possibles);
void retor (map<int, set<char>>& copy);
bool shouldStop (map<int, set<char>>& copy);
bool isSolved (map<int, set<char>>& copy);
int subFinder (int i, int j) {
        int result;
        if (i < 3 && j < 3) result = 11;
        if (i < 3 && (j>= 3 && j <6)) result = 14;
        if (i < 3 && (j >= 6 && j < 9)) result = 17;
        if ((i >= 3 && i < 6) && j < 3) result = 41;
        if ((i >= 3 && i < 6) && (j>= 3 && j <6)) result = 44;
        if ((i >= 3 && i < 6) && (j>= 6 && j <9)) result = 47;
        if ((i >= 6 && i < 9) && j < 3) result = 71;
        if ((i >= 6 && i < 9) && (j>= 3 && j <6)) result = 74;
        if ((i >= 6 && i < 9) && (j>= 6 && j <9)) result = 77;
        return result;
        }

vector<char> subPossibles (int i, int j) {
    vector<vector<char>>& board = *boardPtr;
    int pos = subFinder(i,j); 
    int y = pos/10;
    int x = pos - (y*10);
    y--;
    x--;
    vector<char> temp;
    for (int c = y; c <= y + 2; c++){
        vector<char> row = board[c];
        for (int d = x; d <= x + 2; d++){
            if(row[d] != '.') {
                temp.push_back(row[d]);
            }
        }
    }
    return temp;
    }
 
     void updater ( int id, map <int, set<char>>& possibles) {
            set<char> solvedSet = possibles[id];
            char solution = *solvedSet.begin();
            int row = id/1000;
            int column = (id - (row*1000))/100;
            int sub = id - ((row*1000) + (column*100));
            for (auto& [key,value] : possibles) {
                int r = key/1000;
                int c = (key - (r*1000))/100;
                int s = key - ((r*1000) + (c*100));
                if (row == r || column == c || sub == s) {
                    value.erase(solution);                 
                    }
                }
            possibles.erase(id);
            solver(possibles);
            
        }
        
        int q = 0;
    
    void solver(map <int, set<char>>& possibles) {
        int p = 0;
        vector<vector<char>>& board = *boardPtr;
        if (possibles.empty()) return;
        for (auto& [key,value] : possibles){
            if (value.size() == 1 &&  q == 0 ) {
                p++;
                char solution = *value.begin();
                int row = (key/1000) - 1;
            int column = ((key - ((row + 1)*1000))/100) -1;
                board[row][column] = solution;
                updater(key, possibles);
                break;
                }
            }
            if (!possibles.empty() && p == 0) {
                set<int> subs = {11, 17, 41, 44, 47, 71, 77, };
                vector<int> specialKeys;
                for (auto& [key,value] : possibles) {
                    if (value.size() > 1) {
                    int r = key/1000;
                    int c = (key - (r*1000))/100;
                    int s = key - ((r*1000) + (c*100));
                    if (subs.find(s) != subs.end()) {
                        specialKeys.push_back(key);
                        subs.erase(s);
                    }
                    }
                    
                } 
                if (specialKeys.size() < 5) {
                for (auto& [key,value] : possibles) {
                    if (specialKeys.size() < 5){
                    int r = key/1000;
                    int c = (key - (r*1000))/100;
                    int s = key - ((r*1000) + (c*100));
                    set<int> subs = {11, 17, 41, 44, 47, 71, 77, };
                    if (subs.find(s) == subs.end()) {
                        specialKeys.push_back(key);
                        subs.erase(s);
                    }
                    if (specialKeys.size() == 5 ) break;
                        }
                }

                }
                shuffler(specialKeys, possibles);
                q++;
            }
        } 
        
    void shuffler (vector<int> specialKeys, map <int, set<char>>& possibles){
        set<char> firstguess = possibles[specialKeys[0]];
        set<char> secondguess = possibles[specialKeys[1]];
       set<char> thirdguess = possibles[specialKeys[2]];
        set<char> fourthguess = possibles[specialKeys[3]];
        set<char> fifthguess = possibles[specialKeys[4]];
 for (char a : firstguess) {
        for (char b : secondguess) {
        for (char c : thirdguess) {
        for (char d : fourthguess) {
        for (char e : fifthguess) {
            map<int, set<char>> copy = possibles; 
            
            copy[specialKeys[0]].clear();
            copy[specialKeys[0]].insert(a);
            copy[specialKeys[1]].clear();
            copy[specialKeys[1]].insert(b);
            copy[specialKeys[2]].clear();
            copy[specialKeys[2]].insert(c);
            copy[specialKeys[3]].clear();
            copy[specialKeys[3]].insert(d);
            copy[specialKeys[4]].clear();
            copy[specialKeys[4]].insert(e);
            
            retor(copy);
            
            if (shouldStop(copy)) {
                continue;
            }
            else {
                if (isSolved(copy)) {
                    q = 0;
                    solver(copy);
                }
               else {
                   
                   solver(copy);
                   
               }

            }
        
        }
        }
        }   
        }
        }
   };
   map<int,char> guessedOne;
   map<int,char> guessedTwo;
    void implement ( map<int,char> guessed,  map<int, set<char>>& copy) {
        guessedTwo = guessed;
        if (guessedOne == guessedTwo) return;
        if (isSolved(copy) ) return;

        for (auto& [key, value] : guessed) {
            char solution = value;
            int row = key/1000;
            int column = (key - (row*1000))/100;
            int sub = key - ((row*1000) + (column*100));
            for (auto& [k,v] : copy) {
                
                if (!v.empty() && key != k ) {
                int r = k/1000;
                int c = (k - (r*1000))/100;
                int s = k - ((r*1000) + (c*100));
                if (row == r || column == c || sub == s) {
                    v.erase(solution);                 
                    }
                }
                else if (key == k) continue;
                else return;
            }
        }
        guessedOne = guessed;
        guessed.clear();
        retor(copy);
    }
    
    void retor (map<int, set<char>>& copy) {
        map <int,char> guessed;
        for (auto& [key,value] : copy) {
           if (value.size() == 0) {
               return;
           }
           else if (value.size() == 1) {
               char a = *value.begin();
               guessed.insert({key,a});
           }
        }
        guessedTwo = guessed;
        implement(guessed, copy);
    }
    
    bool shouldStop (map<int, set<char>>& copy) {
         for (auto& [key, value] : copy) {
             if (value.size() == 0) {
                 return true;
             }
         }
        return false;
    }
    
    bool isSolved (map<int, set<char>>& copy) {
         for (auto& [key, value] : copy) {
             if (value.size() != 1 ) {
                 return false;
             }
         }
        return (!shouldStop(copy) && true);
    }



int main() {
    /*  {
            {'.','.','.','2','.','.','.','6','3'},
            {'3','.','.','.','.','5','4','.','1'},
            {'.','.','1','.','.','3','9','8','.'},
            {'.','.','.','.','.','.','.','9','.'},
            {'.','.','.','5','3','8','.','.','.'},
            {'.','3','.','.','.','.','.','.','.'},
            {'.','2','6','3','.','.','5','.','.'},
            {'5','.','3','7','.','.','.','.','8'},
            {'4','7','.','.','.','1','.','.','.'}
        
        };  
        {
                    {'.','.','9','7','4','8','.','.','.'},
                    {'7','.','.','.','.','.','.','.','.'},
                    {'.','2','.','1','.','9','.','.','.'},
                    {'.','.','7','.','.','.','2','4','.'},
                    {'.','6','4','.','1','.','5','9','.'},
                    {'.','9','8','.','.','.','3','.','.'},
                    {'.','.','.','8','.','3','.','2','.'},
                    {'.','.','.','.','.','.','.','.','6'},
                    {'.','.','.','2','7','5','9','.','.'}
                };
                
                {
                {'5','3','.','.','7','.','.','.','.'},
                {'6','.','.','1','9','5','.','.','.'},
                {'.','9','8','.','.','.','.','6','.'},
                {'8','.','.','.','6','.','.','.','3'},
                {'4','.','.','8','.','3','.','.','1'},
                {'7','.','.','.','2','.','.','.','6'},
                {'.','6','.','.','.','.','2','8','.'},
                {'.','.','.','4','1','9','.','.','5'},
                {'.','.','.','.','8','.','.','7','9'}
                };
                
        */
vector<vector<char>> board = 
                            {
                {'.','.','.','.','.','.','.','.','.'},
                {'.','9','.','.','1','.','.','3','.'},
                {'.','.','6','.','2','.','7','.','.'},
                {'.','.','.','3','.','4','.','.','.'},
                {'2','1','.','.','.','.','.','9','8'},
                {'.','.','.','.','.','.','.','.','.'},
                {'.','.','2','5','.','6','4','.','.'},
                {'.','8','.','.','.','.','.','1','.'},
                {'.','.','.','.','.','.','.','.','.'}
                };   
                   
     boardPtr = &board;
    map<int, set<char>> possibles;
        for (int i = 0; i < board.size(); i++) {
            for (int j = 0; j < board.size(); j++) {
                if (board[i][j] == '.') {
                    set<char> nums= {'1','2','3','4','5','6','7','8','9'};

                    for (int k = 0; k < board.size(); k++) {
                        if ((nums.find(board[i][k])) != nums.end()){
                            nums.erase(board[i][k]);
                        }
                    }
                    for (int l = 0; l < board.size(); l++) {
                        if ((nums.find(board[l][j])) != nums.end()){
                            nums.erase(board[l][j]);
                        }
                    }
                    vector<char> sub = subPossibles(i,j);
                    for (int m = 0; m < sub.size(); m++) {
                        if (nums.find(sub[m]) != nums.end()) {
                            nums.erase(sub[m]);
                        }
                    }
                    int key = (i+1) * 1000 + (j+1)*100 + subFinder(i,j);
                    possibles.insert({key, nums});
                }
            }
        }
        solver(possibles);
        cout << "[" << endl;
        for (int i = 0; i < board.size(); i++) {
            cout << "[";
            for (int j = 0; j < board.size(); j++) {
               if (j == 0) {
                   cout << board[i][j];
               } 
               else  cout << ","<< board[i][j];
              }
             if (i == board.size() -1) {
                 cout << "]" << endl;
             }
            else cout << "]," << endl;
        }
        cout << "]";

    return 0;
}
