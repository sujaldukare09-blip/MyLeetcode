class Solution {
public:
    int minDeletion(string s, int k) {

        vector<int> freq(26, 0);

        // Frequency Count
        for (char ch : s) {
            freq[ch - 'a']++;
        }

        vector<int> counts;

        // Store non-zero frequencies
        for (int f : freq) {
            if (f > 0) {
                counts.push_back(f);
            }
        }

        // Sorting
        sort(counts.begin(), counts.end());

        int ans = 0;
        int distinct = counts.size();

        // Greedy Deletion
        for (int i = 0; distinct > k; i++) {
            ans += counts[i];
            distinct--;
        }

        return ans;
    }
};