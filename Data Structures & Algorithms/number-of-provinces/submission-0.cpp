class DSU{
    public:
    vector<int> parent; 
    vector<int> size; 

    public: 
    DSU(int x) : size(x, 1)
    {
        for(int i = 0; i < x; i++)
        {
            parent.push_back(i); 
        }
    }

    int find(int x)
    {
        if (parent[x] == x)
        {
            return x; 
        }
        return parent[x] = find(parent[x]); 
    }

    void mergeBySize(int i, int j)
    {
        int rootX = find(i); 
        int rootY = find(j); 

        if (rootX == rootY)
        {
            return; 
        }

        if (size[rootX] > size[rootY])
        {
            parent[rootY] = parent[rootX]; 
            size[rootX] += size[rootY]; 
        }
        else
        {
            parent[rootX] = parent[rootY]; 
            size[rootY] += size[rootX]; 
        }
    }

};


class Solution {
public:
    int findCircleNum(vector<vector<int>>& isConnected) {
        DSU d(isConnected.size()); 
        for (int i = 0; i < isConnected.size(); i ++)
        {
            for (int j = 0; j < isConnected.size(); j++)
            {
                if (isConnected[i][j] == 1)
                {
                    d.mergeBySize(i, j); 
                }
            }
        }

        int provinces = 0; 
        for (int i = 0; i < d.parent.size(); i++)
        {
            if (d.parent[i] == i)
            {
                provinces++; 
            }
        }

        return provinces; 
    }
};