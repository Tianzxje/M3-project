#ifndef RECOMMENDER_H
#define RECOMMENDER_H

#include <vector>
#include "MovieManager.h"
#include "UserManager.h"
#include "RatingManager.h"

class Recommender {
private:
    MovieManager& movieManager;
    UserManager& userManager;
    RatingManager& ratingManager;

public:
    Recommender(
        MovieManager& movieManager,
        UserManager& userManager,
        RatingManager& ratingManager
    );

    std::vector<Movie> recommend(
        int targetUserId,
        int topN = 5
    );
};

#endif