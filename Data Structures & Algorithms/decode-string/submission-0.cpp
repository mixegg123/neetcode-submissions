class Solution {
public:
    string decodeString(string s) {
        //stack
        stack<pair<string, int>> st;

        int num = 0;
        string cur;
        for(char c: s)
        {
            if(isdigit(c))
            {
                num*=10;
                num += (c-'0');
            }

            if(isalpha(c))
                cur += c;

            if(c == '[')
            {
                st.push({cur, num});
                num = 0;
                cur = "";
            }

            if(c == ']')
            {
                string tmp = "";
                auto [prefix, number] = st.top();st.pop();
                while(number--)
                    tmp+=cur;
                cur = prefix + tmp;               
            }

        }
        return cur;
    }
/*
// LC 394 Decode String — stack 存「外層的狀態」
//
// 裡面的括號先做完,外層先暫停 → 後進先出 → stack
//
// 變數:
//   string cur = 這一層目前組好的整段字串(不是 char!)
//   int    num = 正在讀的重複次數
//   stack<pair<string,int>> = {外層字串, 重複次數}
//
// 四種字元:
//   數字 → num = num*10 + (c-'0')        12[a] 要讀成 12
//   字母 → cur += c                      接上去,不是蓋掉
//   '['  → push {cur, num},兩個都清空    暫停外層,進入裡層
//   ']'  → pop {prev, k}                 裡層做完,回到外層
//          cur = prev + cur 重複 k 次    外面在前,重複在後
//
// 2[a3[b]]:
//   [  存 ("", 2)
//   a  cur = "a"
//   [  存 ("a", 3)
//   b  cur = "b"
//   ]  "a" + "bbb"        → cur = "abbb"
//   ]  ""  + "abbb" x 2   → cur = "abbbabbb"
//
// 答案就是最後的 cur,不用另外開 ans
// 複雜度:巢狀不深時約 O(輸出長度),不是 O(輸入長度)
//
// 口訣:左括號存檔歸零,右括號讀檔合併
*/
};