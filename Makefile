CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
LDFLAGS = -lpqxx -lpq
TARGET = library_app
SOURCES = main.cpp

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET)

db-setup:
	psql -U your_username -d library_db -f create_tables.sql
	psql -U your_username -d library_db -f insert_data.sql

.PHONY: all clean run db-setup