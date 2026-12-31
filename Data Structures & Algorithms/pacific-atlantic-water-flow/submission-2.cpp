class Solution {
public:
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        int m = heights.size();
        int n = heights[0].size();
        vector<vector<int>> ans;
        vector<vector<bool>> pacific(m, vector<bool>(n, false));
        vector<vector<bool>> atlantic(m, vector<bool>(n, false));

        for(int i = 0; i<n; i++)
        {
            dfs(heights, 0, i, pacific);
            dfs(heights, m-1, i, atlantic);
        }

        for(int i = 0; i<m; i++)
        {
            dfs(heights,i, 0, pacific);
            dfs(heights, i, n-1, atlantic);
        }

        for(int i = 0;i<m;i++)
        {
            for(int j = 0;j<n;j++)
            {
                if(pacific[i][j] && atlantic[i][j])
                    ans.push_back({i, j});   
            }
        }
        return ans;
    }

    void dfs(vector<vector<int>> &h, int x, int y, vector<vector<bool>> &v)
    {
        v[x][y] = true;
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};

        for(int i = 0;i<4;i++)
        {
            int nx = x + dx[i];
            int ny = y + dy[i];
            if(nx<0||nx>=h.size()||ny<0||ny>=h[0].size() ||v[nx][ny])
                continue;
            if(h[x][y] > h[nx][ny])
                continue;
            dfs(h, nx, ny, v);
        }
    }
};
