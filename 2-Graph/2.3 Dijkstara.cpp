// #include <bits/stdc++.h>
// using namespace std;
// using ll = long long;

// vector<ll> dijkstra(int n, vector<vector<pair<int,int>>> &adj, int source) {
//     const ll INF = 1e18;

//     vector<ll> dist(n + 1, INF);

//     priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;

//     dist[source] = 0, pq.push({0, source});

//     while (!pq.empty()) {

//         auto [d, v] = pq.top();
//         pq.pop();

//         if (d > dist[v]) continue;

//         // if (v == target) break;

//         for (auto &[u, w] : adj[v]) {

//             if (d + w < dist[u]) {

//                 dist[u] = d + w;
//                 pq.push({dist[u], u});
//             }
//         }
//     }

//     return dist;
// }

// //instead of going from u to v directly we can go from u to k and then from k to v 
// //to get the minimum path 
// //time Complexity o( n^3 )
// for ( int k = 1 ; k <= n ; k++ ) {
//         for ( int u = 1  ; u <= n ; u++ ) {
//             W[u][u] = 0 ;
//             for ( int v = u + 1 ; v <= n ; v++ ) {
//                 W[u][v] = W[v][u] = min(W[v][u] , W[u][k] + W[k][v]) ;
//             }
//         }
//     }

// // multiple source shortest paths
// // there is multiple source
// priority_queue<pair<ll , ll> , vector<pair<ll , ll>> , greater<>> pq;
//         for ( int i = 1 ; i <= n ; i++ ) {
//             pq.push({i , dist[i]}) ;
//         }
//         while ( !pq.empty() ) {
//             auto[v , w] = pq.top();
//             pq.pop() ;
//             if ( dist[v] < w ) continue;
//             for ( auto&[u , uw] : adj[v] ) {
//                 ll nw = uw + w ;
//                 if ( dist[u] > nw ) {
//                     dist[u] = nw ;
//                     pq.push({u , nw}) ;
//                 }
//             }
//         }
// ////////////////////////////////////////////////////////////////////////

// /*
//     =======================  IDEA (SHORT EXPLANATION) =======================

//     Undirected weighted graph.

//     - Q queries (a , b).
//     - Precompute shortest path between every pair using Dijkstra.

//     For every edge (v <-> u) treat it as a "special shortcut".

//     For each query we choose minimum of:

//         normal path        : D[a][b]
//         via v -> u         : D[a][v] + D[u][b]
//         via u -> v         : D[a][u] + D[v][b]

//     Sum answers of all queries.

//     Try all edges and minimize total sum.

//     ========================================================================
// */

// int N , M , Q ; cin >> N >> M >> Q ;

// vector<pair<int , int>> adj[N + 1] ;
// Matrix dp(N + 1 , Row(N + 1 , INT_MAX)) ;

// for ( int i = 0 ; i < M ; i++ ) {

//     int u , v , w ; cin >> u >> v >> w ;

//     adj[u].push_back({v , w}) ;
//     adj[v].push_back({u , w}) ;

//     dp[u][v] = dp[v][u] = w ;
// }


// // Dijkstra from source S → fills shortest distance array d[]
// function<void(int , vector<int>&)> dijkstra =
// [&](int S , vector<int> &d) {

//     priority_queue<pair<ll , int> , vector<pair<ll , int>> , greater<>> p ;

//     vector<int> dist(N + 1 , INT_MAX) ;

//     dist[S] = 0 ;
//     p.push({0 , S}) ;

//     while ( !p.empty() ) {

//         auto [w , v] = p.top() ;
//         p.pop() ;

//         if ( dist[v] < w ) continue ;

//         for ( auto&[u , W] : adj[v] ) {

//             ll nw = w + W ;

//             if ( nw < dist[u] ) {

//                 dist[u] = nw ;
//                 p.push({nw , u}) ;
//             }
//         }
//     }

//     d = dist ;
// };


// // queries
// vector<pair<int , int>> op ;

// for ( int i = 1 ; i <= Q ; i++ ) {

//     int a , b ; cin >> a >> b ;
//     op.push_back({a , b}) ;
// }


// // all-pairs shortest paths
// Matrix D(N + 1 , Row(N + 1 , INT_MAX)) ;

// for ( int i = 1 ; i <= N ; i++ )
//     dijkstra(i , D[i]) ;


// ll res = INT_MAX ;


// // try every edge as special shortcut
// for ( int v = 1 ; v <= N ; v++ ) {

//     for ( auto&[u , w] : adj[v] ) {

//         ll sum = 0 ;

//         for ( auto&[a , b] : op )
//             sum += min({ D[a][b] , D[a][v] + D[u][b] , D[a][u] + D[v][b] });

//         res = min(res , sum) ;
//     }
// }

// cout << res << "\n" ;