class Twitter {

    unordered_map<int, unordered_set<int>> followMap; // userId, follower list 
    unordered_map<int, vector<pair<int, int>>> tweetMap; // userId, pair<timer, tweetid>
    int timer;
    using Entry = tuple<int, int, int, int>; // {timer, tweetId, uid, idx}
public:
    Twitter() {
        timer = 0;
    }
    
    void postTweet(int userId, int tweetId) {
        tweetMap[userId].push_back({++timer, tweetId});
    }

void pushLatest(int uid, priority_queue<Entry>& feed)
{
    auto it = tweetMap.find(uid);
    if(it==tweetMap.end() || it->second.empty())
        return;

    int idx = static_cast<int>(it->second.size()) - 1;
    feed.push({it->second[idx].first, it->second[idx].second, uid, idx});
}

vector<int> getNewsFeed(int userId) {
        
        priority_queue<Entry> feed;
        /*auto pushLatest = [&](int uid) {
            auto it = tweetMap.find(uid);
            if (it != tweetMap.end() && !it->second.empty()) {
                int idx = static_cast<int>(it->second.size()) - 1;
                feed.push({it->second[idx].first, it->second[idx].second, uid, idx});
            }
        }; */

        pushLatest(userId, feed);        
        for (int followeeId : followMap[userId]) {
            if (followeeId != userId) {
                pushLatest(followeeId,feed);
            }
        }

        vector<int> ret;
        ret.reserve(10);

        while( !feed.empty() && ret.size() < 10)
        {
            auto [t, tid, uid, idx] = feed.top();
            feed.pop();
            ret.push_back(tid);

            //add to feed from same uid
            if(idx > 0)
            {
                auto& tlist = tweetMap[uid];
                feed.push({tlist[idx-1].first, tlist[idx-1].second, uid, idx-1});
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
