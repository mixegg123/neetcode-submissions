class Solution {
public:
    int rangeBitwiseAnd(int left, int right) {

        while(left<right)
        {
            //1100
            //1101
            //1110
            //1111
            //100000
             right &= (right-1);
       }
        return right;
    }
};