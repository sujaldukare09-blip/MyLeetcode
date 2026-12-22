class Solution {
public:
    int threeSumClosest(vector<int>& nums, int target) {

        // Step 1: Array ko ascending order mein sort karo
        sort(nums.begin(), nums.end());

        // Step 2: Initially first 3 elements ka sum closest maan lo
        int closest = nums[0] + nums[1] + nums[2];

        // Step 3: Ek element fix karne ke liye loop
        // Last 2 elements ke liye jagah chhodni hai
        for (int i = 0; i < nums.size() - 2; i++) {

            // Step 4: Left pointer fix element ke next index par
            int left = i + 1;

            // Right pointer array ke last index par
            int right = nums.size() - 1;

            // Step 5: Jab tak left aur right cross nahi hote
            while (left < right) {

                // Step 6: 3 elements ka sum calculate karo
                int sum = nums[i] + nums[left] + nums[right];

                // Step 7: Check karo current sum target ke kitna close hai
                // Agar current difference kam hai toh closest update karo
                if (abs(sum - target) < abs(closest - target)) {
                    closest = sum;
                }

                // Step 8: Agar exact target mil gaya
                // Toh directly return kar do
                if (sum == target) {
                    return sum;
                }

                // Step 9: Agar sum target se chhota hai
                // Toh left pointer aage badhao
                // Kyunki sorted array mein bada number chahiye
                else if (sum < target) {
                    left++;
                }

                // Step 10: Agar sum target se bada hai
                // Toh right pointer peeche lao
                // Kyunki humein chhota number chahiye
                else {
                    right--;
                }
            }
        }

        // Step 11: Sabhi combinations check hone ke baad
        // Sabse closest sum return karo
        return closest;
    }
};