class Solution {
public:
    int tribonacci(int n) {
       //T3 = T2 + T1 + T0 
       int t2 = 1, t1 = 1, t0 = 0;
        if(n<=2)
            return !n ?n: 1;
       
       int ans = 0;
       while(n>2)
       {
            ans = t2 + t1 + t0;
            //update: t3 = ans, t1 = t2, t0 = t1..
            t0 = t1;
            t1 = t2;
            t2 = ans;

            n--;
       }

       return ans;
    }
};