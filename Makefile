CXX = g++
CXXFLAGS = -std=c++17 -Wall -g -Iinclude

TARGET = app

OBJS = \
    src/main.o \
    src/Movie.o \
    src/User.o \
    src/Rating.o \
    src/MovieManager.o \
    src/UserManager.o \
    src/RatingManager.o \
    src/SimilarityCalculator.o \
    src/Recommender.o

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f src/*.o $(TARGET)