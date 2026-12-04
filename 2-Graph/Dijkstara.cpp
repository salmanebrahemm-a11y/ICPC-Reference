#include <bits/stdc++.h>
using namespace std;

const int N = 2e6;
int n , m , dis[N], st , ed , partent[N];
vector<pair<int , int >>adj[N];
bool vis[N];

void Dijkstra(int start){
    priority_queue<pair<int , int > , vector<pair<int , int > > , greater<pair<int , int>>> pq;
    pq.push({0 , start});

    while (!pq.empty())
    {
        pair<int , int> p =pq.top();
        pq.pop();
        int node = p.second , cost = p.first ; 

        if(vis[node]) continue; 
        vis[node] = 1 ;
        dis[node] = cost ; 

        for(auto [a , b ] : adj[node]){
            if(!vis[a])
            {
                if(cost+b < dis[a] ){
                    dis[a] = cost+b;
                    partent[a] = node ; 
                    pq.push({cost + b , a});
                }
            }
        }
    }
}