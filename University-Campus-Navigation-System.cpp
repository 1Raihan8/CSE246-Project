#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>
using namespace std;

struct Edge{
    int u, v, w;
};

int parent[20];
int d[20][20];
int cnt[20][20];
int deg[20];

int findSet(int x){
    if(parent[x] == x){
        return x;
    }
    return parent[x] = findSet(parent[x]);
}

// minimum weight matching
vector<int> odd;
bool used[20];
vector<pair<int,int>> cur, bestPairs;
int bestCost = INT_MAX;

void match(int cost){
    int i = -1;
    for(int k = 0; k < (int)odd.size(); k++){
        if(!used[k]){
            i = k; break;
        }
    }
    if(i == -1){
        if(cost < bestCost){
            bestCost = cost;
            bestPairs = cur;
        }
        return;
    }

    used[i] = true;
    for(int j = i + 1; j < (int)odd.size(); j++){
        if(!used[j]){
            used[j] = true;
            cur.push_back({odd[i], odd[j]});
            match(cost + d[odd[i]][odd[j]]);
            cur.pop_back();
            used[j] = false;
        }
    }
    used[i] = false;
}

int main(){
    int V = 10;
    int E = 45;

    vector<string> name = {
        "Main Gate",
        "Admin Building",
        "Central Library",
        "CSE Dept",
        "Physics Lab",
        "Chemistry Lab",
        "EEE Dept",
        "Admission Office",
        "Registrar Office",
        "BBA Dept"
    };

    vector<Edge> edges = {
        {0, 1, 250},
        {0, 2, 391},
        {0, 3, 570},
        {0, 4, 522},
        {0, 5, 354},
        {0, 6, 671},
        {0, 7, 447},
        {0, 8, 354},
        {0, 9, 640},
        {1, 2, 158},
        {1, 3, 335},
        {1, 4, 354},
        {1, 5, 250},
        {1, 6, 461},
        {1, 7, 206},
        {1, 8, 180},
        {1, 9, 391},
        {2, 3, 180},
        {2, 4, 224},
        {2, 5, 206},
        {2, 6, 304},
        {2, 7, 180},
        {2, 8, 269},
        {2, 9, 269},
        {3, 4, 206},
        {3, 5, 316},
        {3, 6, 158},
        {3, 7, 255},
        {3, 8, 400},
        {3, 9, 158},
        {4, 5, 180},
        {4, 6, 180},
        {4, 7, 391},
        {4, 8, 492},
        {4, 9, 364},
        {5, 6, 354},
        {5, 7, 381},
        {5, 8, 424},
        {5, 9, 453},
        {6, 7, 412},
        {6, 8, 552},
        {6, 9, 283},
        {7, 8, 158},
        {7, 9, 224},
        {8, 9, 381}
    };

    for(int i = 0; i < E; i++){
        d[edges[i].u][edges[i].v] = edges[i].w;
        d[edges[i].v][edges[i].u] = edges[i].w;
    }

    cout << "===== University Campus Navigation System =====\n\n";
    cout << "Campus buildings:\n";
    for(int i = 0; i < V; i++){
        cout << i << " - " << name[i] << "\n";
    }

    int start;
    cout << "\nEnter your starting building number: ";
    cin >> start;
    if(start < 0 || start >= V){
        cout << "Invalid building number!\n";
        return 0;
    }

    // MST using Kruskal
    sort(edges.begin(), edges.end(), [](Edge a, Edge b){return a.w < b.w;});

    for(int i = 0; i < V; i++){
        parent[i] = i;
    }

    vector<Edge> mst;
    for(auto e : edges){
        int a = findSet(e.u);
        int b = findSet(e.v);
        if(a != b){
            parent[a] = b;
            mst.push_back(e);
        }
    }

    // Odd degree vertices
    for(auto e : mst){
        deg[e.u]++;
        deg[e.v]++;
    }

    for(int i = 0; i < V; i++){
        if (deg[i] % 2 == 1) odd.push_back(i);
    }

    match(0);

    // Combine MST + matching into one multigraph
    for(auto e : mst){
        cnt[e.u][e.v]++;
        cnt[e.v][e.u]++;
    }

    for(auto p : bestPairs){
        cnt[p.first][p.second]++;
        cnt[p.second][p.first]++;
    }

    // Euler tour
    vector<int> st, euler;
    st.push_back(start);
    while(!st.empty()){
        int u = st.back();
        int next = -1;
        for(int v = 0; v < V; v++){
            if (cnt[u][v] > 0) { next = v; break; }
        }

        if(next != -1){
            cnt[u][next]--;
            cnt[next][u]--;
            st.push_back(next);
        }else{
            euler.push_back(u);
            st.pop_back();
        }
    }

    // Shortcut
    vector<bool> visited(V, false);
    vector<int> route;
    for(int x : euler){
        if(!visited[x]){
            visited[x] = true;
            route.push_back(x);
        }
    }
    route.push_back(start);

    int total = 0;
    for(int i = 0; i + 1 < (int)route.size(); i++){
        total += d[route[i]][route[i + 1]];
    }

    cout << "\nBest visiting sequence:\n";
    for(int i = 0; i < (int)route.size(); i++){
        cout << name[route[i]];
        if(i + 1 < (int)route.size()){
            cout << " -> ";
        }
    }
    cout << "\n\nTotal walking distance: " << total << " meters\n";

    return 0;
}