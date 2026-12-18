class Solution {
public:
    using ll = long long;

    struct Line {
        ll m, b;

        ll get(ll x) {
            return m * x + b;
        }
    };

    bool bad(Line a, Line b, Line c) {
        return (__int128)(b.b - a.b) * (b.m - c.m)
             >= (__int128)(c.b - b.b) * (a.m - b.m);
    }

    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        vector<ll> pn(n + 1, 0), pc(n + 1, 0);

        for (int i = 0; i < n; i++) {
            pn[i + 1] = pn[i] + nums[i];
            pc[i + 1] = pc[i] + cost[i];
        }

        const ll INF = LLONG_MAX / 4;

        vector<vector<ll>> dp(n + 1,
                              vector<ll>(n + 1, INF));

        dp[0][0] = 0;

        for (int g = 1; g <= n; g++) {

            deque<Line> dq;

            for (int r = g; r <= n; r++) {

                int j = r - 1;

                if (dp[j][g - 1] != INF) {

                    Line cur = {
                        -pc[j],
                        dp[j][g - 1]
                    };

                    while (dq.size() >= 2 &&
                           bad(dq[dq.size() - 2],
                               dq.back(), cur)) {
                        dq.pop_back();
                    }

                    dq.push_back(cur);
                }

                ll x = pn[r] + 1LL * k * g;

                while (dq.size() >= 2 &&
                       dq[1].get(x) <= dq[0].get(x)) {
                    dq.pop_front();
                }

                dp[r][g] =
                    x * pc[r] + dq.front().get(x);
            }
        }

        ll ans = INF;

        for (int g = 1; g <= n; g++) {
            ans = min(ans, dp[n][g]);
        }

        return ans;
    }
};