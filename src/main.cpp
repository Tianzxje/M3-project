#include <iostream>
#include <vector>
#include "MovieManager.h"
#include "UserManager.h"
#include "RatingManager.h"
#include "Recommender.h"

using namespace std;

void printMenu() {

    cout << "\n===== Movie Recommender =====" << endl;
    cout << "1. Add movie" << endl;
    cout << "2. Show movies" << endl;
    cout << "3. Add user" << endl;
    cout << "4. Show users" << endl;
    cout << "5. Add rating" << endl;
    cout << "6. Show ratings" << endl;
    cout << "7. Recommend movies" << endl;
    cout << "0. Exit" << endl;
    cout << "Select: ";
}

int main() {

    MovieManager movieManager;
    UserManager userManager;
    RatingManager ratingManager;

    movieManager.loadFromFile("data/movies.csv");
    userManager.loadFromFile("data/users.csv");
    ratingManager.loadFromFile("data/ratings.csv");

    Recommender recommender(
        movieManager,
        userManager,
        ratingManager
    );
    int choice;

    do {

        printMenu();
        cin >> choice;

        if (choice == 1) {

            int id;
            string title;
            int year;
            double rating;

            cout << "Movie ID: ";
            cin >> id;

            cin.ignore();

            cout << "Title: ";
            getline(cin, title);

            cout << "Year: ";
            cin >> year;

            cout << "Rating: ";
            cin >> rating;

            movieManager.addMovie(
                Movie(id, title, year, rating)
            );

            cout << "Movie added!" << endl;
        }

        else if (choice == 2) {
            movieManager.printAll();
        }

        else if (choice == 3) {

            int id;
            string name;
            int age;

            cout << "User ID: ";
            cin >> id;

            cin.ignore();

            cout << "Name: ";
            getline(cin, name);

            cout << "Age: ";
            cin >> age;

            userManager.addUser(
                User(id, name, age)
            );

            cout << "User added!" << endl;
        }

        else if (choice == 4) {
            userManager.printAll();
        }

        else if (choice == 5) {

            int userId;
            int movieId;
            int score;

            cout << "User ID: ";
            cin >> userId;

            cout << "Movie ID: ";
            cin >> movieId;

            cout << "Score (1~5): ";
            cin >> score;

            ratingManager.addRating(
                Rating(userId, movieId, score)
            );

            cout << "Rating added!" << endl;
        }

        else if (choice == 6) {
            ratingManager.printAll();
        }

        else if (choice == 7) {

            int userId;

            cout << "Target User ID: ";
            cin >> userId;

            vector<Movie> recommendations =
                recommender.recommend(userId, 5);

            if (recommendations.empty()) {

                cout << "No recommendations available."
                     << endl;
            }

            else {

                cout << "\nRecommended Movies:" << endl;

                for (const Movie& movie
                        : recommendations) {

                    cout << movie << endl;
                }
            }
        }

    } while (choice != 0);

    movieManager.saveToFile("data/movies.csv");
    userManager.saveToFile("data/users.csv");
    ratingManager.saveToFile("data/ratings.csv");

    cout << "Saved successfully!" << endl;

    return 0;
}