#include <iostream>
using namespace std;
#include  <queue>
#include <random>
#include <chrono>
#include <fstream>

void bfs(int n, int na[], int oa[], int distance[], int source){
    queue<int> store;
    store.push(source);
    distance[source] = 0;
    
    bool visited[n] = {false};
    visited[source] = true;
    
    while(store.size() != 0){
        int temp = store.front();
        int i = (temp > 0) ? oa[temp-1] : 0;
        for(; i < oa[temp]; i++){
            if(!visited[na[i]]){
                store.push(na[i]);
                distance[na[i]] = min(distance[temp]+1, distance[na[i]]);
                visited[na[i]] = true;
            }
        }
        store.pop();
    }
}

int main(){
    
    std::ifstream inputFile("graph.txt");

    if(inputFile.is_open()){
        int n, m; 
        inputFile >> n;
        inputFile >> m;

        vector<int> Adj[n];
        int na[m], oa[n] = {0}, distance[n] = {int(1e9)};
        na[0] = oa[0] = na[m-1] = oa[n-1] = 1e5;
        while(--na[0]);
        while(--oa[0]);
        while(--na[m-1]);
        while(--oa[n-1]);
        cout << na << ' ' << na + m << " : " << oa << ' ' << oa + n << endl;
        
        for(int i=0; i<m; i++){
            int parent, child;
            inputFile >> parent >> child;
            Adj[parent].push_back(child);
            oa[parent]++;
        }
        
        for(int i=1; i<n; i++)
            oa[i] += oa[i-1];
        
        for(int i=0, j=0; i<m && j<n; i++){
            if(Adj[j].empty()){
                j++;
                i--;
                continue;
            }
            na[i] = (j > 0) ? Adj[j][i-oa[j-1]] : Adj[j][i];
            if(i == oa[j] - 1)
                j++;
        }

        inputFile.close();

        int source = 0;
        
        bfs(n, na, oa, distance, source);
    }
    else{
        cout << "error in opening file";
    }
}