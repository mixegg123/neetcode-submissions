class Solution {
public:
    int islandPerimeter(vector<vector<int>>& grid) {
        //condition to count as 1. boundary, 2. water

        int ans = 0;

#if 1//search directly
        int m = grid.size(), n = grid[0].size();
        for(int i = 0;i<m;i++)
            for(int j = 0;j<n;j++)
            {
                if(grid[i][j] == 1)
                {
                    ans+=4;
                    if(i>0&&grid[i-1][j] == 1)
                        ans-=2;
                    if(j>0&&grid[i][j-1] == 1)
                        ans-=2;
                }
            }
#else
        dfs(grid, 0, 0, ans);
#endif
        return ans;
    }

    void dfs(vector<vector<int>> &g, int x, int y, int &ans)
    {
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
/*
// LC 463 Island Perimeter — O(m·n) 時間、O(1) 空間
//
// 每格陸地 +4;每一對相鄰陸地 −2
//   ┌─┬─┐   中間那條邊,左格算 1 次、右格算 1 次 → 都不是周長 → −2
//   └─┴─┘   4 + 4 − 2 = 6
//
// 只看「上」和「左」:
//   每對鄰居只會被後掃到的那格處理一次,不會重複扣
//   (四個方向都看 → 同一對扣兩次 → 錯)
//
// 帶著走:
//   1 1      (0,0): +4            = 4
//   1 0      (0,1): +4,左有 −2   = 6
//            (1,0): +4,上有 −2   = 8  ✓
//
// 邊界:看上先檢查 i > 0,看左先檢查 j > 0
//
// 等價寫法:每格陸地看四個方向,遇到水或出界就 +1(不用扣)
//
// 口訣:一格四邊,相鄰扣二,只看上左
*/
        g[x][y] = 2;
        ans+=4;
        //上 and 左
        if(x>0 && (g[x-1][y] == 2 || g[x-1][y] == 1))
            ans -=2;
        if(y>0 && (g[x][y-1] == 2 || g[x][y-1] == 1))
            ans -=2;

        for(int i = 0;i<4;i++)
        {
            int nx = x + dx[i];
            int ny = y + dy[i];
            if(nx<0||nx>=g.size()||ny<0||ny>=g[0].size()||g[nx][ny]!=1)
                continue;
            dfs(g, nx, ny, ans);
        }
    }
};