#include <iostream>
using namespace std;
#include  <queue>
#include <random>
#include <chrono>
#include <fstream>

void bfs(int n, vector<int>* Adj, int* distance, int source){
    queue<int> store;
    store.push(source);
    distance[source] = 0;
    int visited[n];
    for (int i=0; i<n; i++){
        visited[i]=0;
    }
    visited[source]=1;
    while (store.size() != 0){
        int temp = store.front();
        for (int child: Adj[temp]){
            if (!visited[child]){
                store.push(child);
                distance[child] = min(distance[source]+1, distance[child]);
                visited[child]=1;
                __builtin_prefetch(Adj+child,0,1);
            } 
        }
        store.pop();
    }
}

int main(){
    
    std::ifstream inputFile("graph.txt");


    if (inputFile.is_open()){
        int n,m; 
        inputFile >> n;
        inputFile >> m;

        vector<int> Adj[n];
        int distance[n];

        for (int i=0; i<n; i++){
            distance[i]=10e8;
        }

        for (int i=0; i<m; i++){
            int parent, child;
            inputFile >> parent >> child;
            Adj[parent].push_back(child);
        }

        inputFile.close();

        int source = 0;

        auto start_time = std::chrono::high_resolution_clock::now();
        bfs(n, Adj, distance, source);
        auto end_time = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);
        std::cout << "Time taken: " << duration.count() << " microseconds" << std::endl;
    }
    else{
        cout << "error in opening file";
    }
}