class Twitter {

    unordered_map<int, unordered_set<int>> followMap; // userId, follower list 
    unordered_map<int, vector<pair<int, int>>> tweetMap; // userId, pair<timer, tweetid>
    int timer;

public:
    Twitter() {
        timer = 0;
    }
    
    void postTweet(int userId, int tweetId) {
        tweetMap[userId].push_back({++timer, tweetId});
    }

vector<int> getNewsFeed(int userId) {
        using Entry = tuple<int, int, int, int>; // {timer, tweetId, uid, idx}
        priority_queue<Entry> feed;

        auto pushLatest = [&](int uid) {
            auto it = tweetMap.find(uid);
            if (it != tweetMap.end() && !it->second.empty()) {
                int idx = static_cast<int>(it->second.size()) - 1;
                feed.push({it->second[idx].first, it->second[idx].second, uid, idx});
            }
        };

        pushLatest(userId);
        for (int followeeId : followMap[userId]) {
            if (followeeId != userId) {
                pushLatest(followeeId);
            }
        }

        vector<int> ret;
        ret.reserve(10);
        while (!feed.empty() && static_cast<int>(ret.size()) < 10) {
            auto [t, tid, uid, idx] = feed.top();
            feed.pop();
            ret.push_back(tid);
            if (idx > 0) {
                const auto& tweets = tweetMap[uid];
                feed.push({tweets[idx - 1].first, tweets[idx - 1].second, uid, idx - 1});
            }
        }
        return ret;
    }
    
    void follow(int followerId, int followeeId) {
        if(followeeId == followerId)
            return;

        followMap[followerId].insert(followeeId);
    }
    
    void unfollow(int followerId, int followeeId) {
        followMap[followerId].erase(followeeId);
    }
};
