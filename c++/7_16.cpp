#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

long long computeTotalTime(const vector<long long>& playOrder, int videoCount, long long threshold, const string& accountType) {
    if (videoCount == 0) return 0;

    long long totalTime = 0;
    long long watchedWithoutAd = 0;
    long long watchedMinutes = 0;
    long long adDuration = 0;
    long long videoLimit = 0;
    long long timeLimit = 0;

    if (accountType == "Premium") {
        adDuration = 1;
        videoLimit = 3;
        timeLimit = threshold;
    } else if (accountType == "Basic") {
        adDuration = 2;
        videoLimit = 2;
        timeLimit = threshold / 2;
    } else {
        adDuration = 3;
        videoLimit = 1;
        timeLimit = threshold / 3;
    }

    for (int i = 0; i < videoCount; ++i) {
        totalTime += playOrder[i];
        watchedWithoutAd++;
        watchedMinutes += playOrder[i];

        bool needAd = false;
        if (i < videoCount - 1) {
            if (watchedWithoutAd >= videoLimit || watchedMinutes >= timeLimit) {
                needAd = true;
            }
        }

        if (needAd) {
            totalTime += adDuration;
            watchedWithoutAd = 0;
            watchedMinutes = 0;
        }
    }
    return totalTime;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int testCases;
    cin >> testCases;

    while (testCases--) {
        string userType;
        int videoCount;
        long long threshold;
        cin >> userType >> videoCount >> threshold;

        vector<long long> videoDurations(videoCount);
        for (int i = 0; i < videoCount; ++i) cin >> videoDurations[i];

        vector<long long> finalOrder;
        long long resultTime = 0;

        if (userType == "Trial") {
            sort(videoDurations.begin(), videoDurations.end());
            finalOrder = videoDurations;
            resultTime = computeTotalTime(finalOrder, videoCount, threshold, userType);

        } else if (userType == "Basic") {
            sort(videoDurations.begin(), videoDurations.end());
            finalOrder.reserve(videoCount);
            int start = 0, end = videoCount - 1;
            while (start <= end) {
                if (start == end) {
                    finalOrder.push_back(videoDurations[start++]);
                } else {
                    finalOrder.push_back(videoDurations[start++]);
                    finalOrder.push_back(videoDurations[end--]);
                }
            }
            resultTime = computeTotalTime(finalOrder, videoCount, threshold, userType);

        } else { // Premium
            sort(videoDurations.begin(), videoDurations.end());
            finalOrder.reserve(videoCount);
            int start = 0, end = videoCount - 1;

            // x + y < k 
            while (start < end - 1) {
                long long x = videoDurations[start];
                int bestYIndex = -1;
                for (int j = end - 1; j > start; --j) {
                    if (x + videoDurations[j] < threshold) {
                        bestYIndex = j;
                        break;
                    }
                }
                if (bestYIndex != -1) {
                    finalOrder.push_back(x);
                    finalOrder.push_back(videoDurations[bestYIndex]);
                    finalOrder.push_back(videoDurations[end]);

                    start++;
                    if (bestYIndex == end) {
                        end--;
                    } else {
                        videoDurations.erase(videoDurations.begin() + bestYIndex);
                        end--;
                    }
                } else {
                    break;
                }
            }

            // x + y >= k
            while (start < end && videoDurations[start] + videoDurations[end] >= threshold) {
                finalOrder.push_back(videoDurations[start]);
                finalOrder.push_back(videoDurations[end]);
                start++;
                end--;
            }

            // each >= k
            while (start <= end) {
                finalOrder.push_back(videoDurations[end--]);
            }

            resultTime = computeTotalTime(finalOrder, videoCount, threshold, userType);
        }

        for (int i = 0; i < videoCount; ++i) {
            cout << finalOrder[i] << (i == videoCount - 1 ? "\n" : " ");
        }
        cout << resultTime << "\n";
    }
    return 0;
}
