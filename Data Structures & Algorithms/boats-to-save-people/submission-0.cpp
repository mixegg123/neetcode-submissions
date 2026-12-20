class Solution {
public:
    int numRescueBoats(vector<int>& people, int limit) {
        //1 2 4 6
        sort(people.begin(), people.end());
        int l = 0, r = people.size() - 1;
        int board = 0;
        while(l<=r)
        {
            if(people[l] + people[r] <=limit)
            {
                l++;
            }
            r--;
            board++;
        }

        return board;
    }
};