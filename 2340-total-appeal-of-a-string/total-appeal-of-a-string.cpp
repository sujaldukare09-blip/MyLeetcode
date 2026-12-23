class Solution {
public:
    long long appealSum(string s) {

        long long ans = 0;
        long long sum = 0;

        vector<int> last(26, -1);

        for (int i = 0; i < s.size(); i++) {

            int ch = s[i] - 'a';

            sum += i - last[ch];

            last[ch] = i;

            ans += sum;
        }

        return ans;
    }
};