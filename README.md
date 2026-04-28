# Kanava

## Requirements what have been done:
**Classes:**
1. **MediaResource** (Abstract Base Class) - `/src/model/MediaResource.h`
2. **Song** - `/src/model/Song.h`
3. **Podcast** - `/src/model/Podcast.h`
4. **Playlist** - `/src/model/Playlist.h`
5. **State** - `/src/controller/State.h`
6. **AudioEngine** - `/src/controller/AudioEngine.h`
7. **LibraryView** - `/src/view/library/LibraryView.h`
8. **PlayerView** - `/src/view/player_bar/PlayerView.h`
9. **VisualizerView** - `/src/view/visuals/VisualizerView.h`

**Total: 9 classes** 

---
**Abstract Class:**
- **MediaResource** - Contains pure virtual
---

**Inheritance Hierarchy:**

```
MediaResource (Abstract Base Class)
    ├─ Song (Concrete Class)
    └─ Podcast (Concrete Class)
```

**Example in Song.h:**
```cpp
class Song : public MediaResource {
public:
    void play(AudioEngine& engine) override;
    std::string getInfo() const override;
    // ... other implementations
};
```

**Example in Podcast.h:**
```cpp
class Podcast : public MediaResource {
public:
    void play(AudioEngine& engine) override;
    std::string getInfo() const override;
    // ... other implementations
};
```

**Usage in State.cpp:**
```cpp
std::vector<std::shared_ptr<MediaResource>> libraryItems;
// Can store both Song and Podcast via base class pointer
libraryItems.push_back(std::make_shared<Song>(...));
libraryItems.push_back(std::make_shared<Podcast>(...));
```
---

**Polymorphic Behavior:**

The `State::playEntry()` method demonstrates polymorphism:
```cpp
void State::playEntry(const LibraryEntry& entry) {
    // entry.item is shared_ptr<MediaResource>
    // At runtime, it points to either Song or Podcast
    currentItem->play(audioEngine);  // Calls correct derived class method
    currentItem->incrementPlayCount(); // Uses overridden method
}
```
**Vector of Polymorphic Objects:**
```cpp
// In LibraryView::loadMediaFromCSV()
std::vector<std::shared_ptr<MediaResource>> library;

// Parse CSV and add derived objects
if (type == "Song") {
    item = std::make_shared<Song>(song);
} else if (type == "Podcast") {
    item = std::make_shared<Podcast>(podcast);
}
library.push_back(item);  // Same container for both types

// Later: iterate and call virtual methods
for (const auto& item : library) {
    item->play(audioEngine);  // Polymorphic call
}
```
---

**Virtual Functions Defined in Base Class (MediaResource):**
```cpp
virtual void play(AudioEngine& engine) = 0;
virtual std::string getInfo() const = 0;
virtual std::string serialize() const = 0;
virtual std::string getTitle() const = 0;
virtual std::string getCreator() const = 0;
virtual std::string getPath() const = 0;
virtual float getDuration() const = 0;
virtual int getPlayCount() const = 0;
virtual std::string getType() const = 0;
virtual std::string getSortKey() const = 0;
```

**Derived Implementations (Song.cpp):**
```cpp
void Song::play(AudioEngine& engine) {
    engine.playFile(path);
    incrementPlayCount();
}

std::string Song::getInfo() const {
    if (artist.empty()) return title;
    return title + " - " + artist;
}

// ... other virtual implementations
```

**Object Manipulation via Pointers (State.cpp):**
```cpp
// Pointer to base class
std::shared_ptr<MediaResource> currentItem;

// Can point to derived class
currentItem = items[index];  // Could be Song or Podcast

// Call virtual function through base pointer
currentItem->play(audioEngine);  // Correct derived version called
std::string info = currentItem->getInfo();  // Polymorphic call

// Get runtime type
std::string type = currentItem->getType();  // Returns "Song" or "Podcast"
```

---

**Operator Overloads in MediaResource.h:**

**1. Equality Operator (`operator==`)**
```cpp
bool operator==(const MediaResource& other) const {
    return getType() == other.getType() && 
           getPath() == other.getPath();
}
```

**2. Less-Than Operator (`operator<`)**
```cpp
bool operator<(const MediaResource& other) const {
    return getSortKey() < other.getSortKey();
}
```

**3. Addition Operator (`operator+`)**
```cpp
std::string operator+(const std::string& extra) const {
    return getInfo() + " " + extra;
}
```
---
**Algorithms Used:**

**1. `std::sort` - Sort items by title**
Location: `Playlist.cpp`
```cpp
void Playlist::sortByTitle() {
    std::sort(items.begin(), items.end(),
        [](const std::shared_ptr<MediaResource> &a, 
           const std::shared_ptr<MediaResource> &b) {
            if (!a || !b) return a != nullptr;
            return *a < *b;  // Uses operator< overload
        });
}
```

**2. `std::shuffle` - Randomize playlist order**
Location: `Playlist.cpp`
```cpp
void Playlist::shuffleItems() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(items.begin(), items.end(), gen);
}
```

**3. `std::remove_if` - Remove items by title**
Location: `Playlist.cpp`
```cpp
bool Playlist::removeByTitle(const std::string &title) {
    auto it = std::remove_if(items.begin(), items.end(), 
        [&title](const std::shared_ptr<MediaResource> &item) {
            return item && item->getTitle() == title;
        });
    bool removed = it != items.end();
    items.erase(it, items.end());
    return removed;
}
```

**4. `std::count_if` - Count items by type**
Location: `Playlist.cpp`
```cpp
std::size_t Playlist::countByType(const std::string &type) const {
    return static_cast<std::size_t>(std::count_if(
        items.begin(), items.end(),
        [&type](const std::shared_ptr<MediaResource> &item) {
            return item && item->getType() == type;
        }));
}
```

**5. `std::find_if` - Find item by title**
Location: `Playlist.cpp`
```cpp
std::shared_ptr<MediaResource> Playlist::findByTitle(
    const std::string &title) const {
    auto it = std::find_if(items.begin(), items.end(), 
        [&title](const std::shared_ptr<MediaResource> &item) {
            return item && item->getTitle() == title;
        });
    return (it != items.end()) ? *it : nullptr;
}
```

**6. `std::any_of` - Check if item exists by path**
Location: `Playlist.cpp`
```cpp
bool Playlist::hasItemByPath(const std::string &path) const {
    return std::any_of(items.begin(), items.end(), 
        [&path](const std::shared_ptr<MediaResource> &item) {
            return item && item->getPath() == path;
        });
}
```

**7. `std::for_each` - Save all items to CSV**
Location: `Playlist.cpp`
```cpp
void Playlist::saveToCsv(const std::string &path) const {
    std::ofstream out(path);
    if (!out.is_open()) {
        throw std::runtime_error("Failed to write playlist CSV: " + path);
    }
    std::for_each(items.begin(), items.end(), 
        [&out](const std::shared_ptr<MediaResource> &item) {
            if (item) {
                out << item->serialize() << "\n";
            }
        });
}
```

**8. `std::transform` - Convert strings to lowercase for search**
Location: `State.cpp`
```cpp
void State::refreshFilteredEntries() {
    // ... loop through items
    std::string info = item->getInfo();
    std::string query = searchQuery;
    
    // Convert both to lowercase for case-insensitive comparison
    std::transform(info.begin(), info.end(), info.begin(), ::tolower);
    std::transform(query.begin(), query.end(), query.begin(), ::tolower);
    
    if (info.find(query) != std::string::npos) {
        filteredEntries.push_back({name, item, i});
    }
}
```
---
**Exception Handling in main.cpp:**
```cpp
try {
    libraryView = std::make_unique<LibraryView>(appState, "../assets/player.csv");
    playerView = std::make_unique<PlayerView>(appState);
    visualizerView = std::make_unique<VisualizerView>(appState);
} catch (const std::exception &e) {
    std::cerr << "Error initializing view: " << e.what() << std::endl;
    // Cleanup and exit gracefully
    return 1;
}
```
---
**File IO**
Location: `LibraryView.cpp` - `generateCSVFromDirectory()`
```cpp
std::ofstream outFile(csvPath);
if (!outFile.is_open()) {
    throw std::runtime_error("Failed to open CSV for writing: " + csvPath);
}

for (const auto &entry : fs::recursive_directory_iterator(directoryPath)) {
    // ... process files ...
    outFile << "Song|" << title << "|" << relPath << "|0|" 
            << artist << "|0|" << playlistName << "\n";
}
```

**2. Reading from CSV File**
Location: `LibraryView.cpp` - `loadMediaFromCSV()`
```cpp
std::ifstream file(csvPath);
if (!file.is_open()) {
    throw std::runtime_error("Failed to open CSV file: " + csvPath);
}

std::string line;
while (std::getline(file, line)) {
    if (line.empty()) continue;
    
    std::vector<std::string> fields = parseCSVLine(line);
    std::string type = fields[0];
    std::string playlistName = fields.size() > 6 ? fields[6] : "Library";
    
    if (type == "Song") {
        Song song = Song::fromCsv(fields);
        item = std::make_shared<Song>(song);
    } else if (type == "Podcast") {
        Podcast podcast = Podcast::fromCsv(fields);
        item = std::make_shared<Podcast>(podcast);
    }
}
file.close();
```
---

**Vector of MediaResource Pointers**
Location: `State.cpp` and `LibraryView.cpp`

```cpp
// Vector container
std::vector<std::shared_ptr<MediaResource>> libraryItems;

// Create objects via factory method
Song song = Song::fromCsv(fields);
item = std::make_shared<Song>(song);
libraryItems.push_back(item);

// Use all defined functions from the class
```
---

## Notes

- Library data is generated from `assets/lib` into `assets/player.csv` at startup.
- Playlists are derived from subfolders under `assets/lib`.
- Playback uses `miniaudio.h` (single-header decoder) placed at `src/vendor/miniaudio.h`.

