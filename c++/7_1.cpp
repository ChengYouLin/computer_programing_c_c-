#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

typedef long long ll;

int getAdDuration(const string& userType) {
    if (userType == "Premium") return 1;
    if (userType == "Basic") return 2;
    return 3; // Trial
}

int getVideoLimit(const string& userType) {
    if (userType == "Premium") return 3;
    if (userType == "Basic") return 2;
    return 1;
}

int getTimeLimit(const string& userType, int k) {
    if (userType == "Premium") return k;
    if (userType == "Basic") return k / 2;
    return k / 3;
}

int simulate(const vector<int>& order, const string& userType, int k) {
    int adDuration = getAdDuration(userType);
    int videoLimit = getVideoLimit(userType);
    int timeLimit = getTimeLimit(userType, k);

    int totalTime = 0, streak = 0, watchTime = 0;
    for (int i = 0; i < order.size(); ++i) {
        totalTime += order[i];
        watchTime += order[i];
        streak++;

        bool playAd = false;
        if (userType == "Trial") playAd = true;
        else if (streak >= videoLimit || watchTime >= timeLimit) playAd = true;

        if (i == order.size() - 1) playAd = false; // no ad after last video

        if (playAd) {
            totalTime += adDuration;
            streak = 0;
            watchTime = 0;
        }
    }
    return totalTime;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        string userType;
        int n, k;
        cin >> userType >> n >> k;
        vector<int> videos(n);
        for (int i = 0; i < n; ++i) cin >> videos[i];

        vector<int> bestOrder = videos;
        int minTime = simulate(videos, userType, k);

        sort(videos.begin(), videos.end());
        do {
            int currentTime = simulate(videos, userType, k);
            if (currentTime < minTime) {
                minTime = currentTime;
                bestOrder = videos;
            }
        } while (next_permutation(videos.begin(), videos.end()));

        for (int v : bestOrder) cout << v << ' ';
        cout << '\n' << minTime << '\n';
    }
    return 0;
}
