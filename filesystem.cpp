#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <chrono>  // as resolution of normal time_t is seconds but when we input things together recent file function fails

using namespace std;

// ----------------------PAIR IMPLEMENTATION-------------------------- //
template <typename T1, typename T2>
struct Pair {
    T1 first;
    T2 second;

    bool operator>(const Pair<T1, T2>& other) const {
        return first > other.first;
    }

    bool operator<(const Pair<T1, T2>& other) const {
        return first < other.first;
    }

    bool operator==(const Pair<T1, T2>& other) const {
        return first == other.first && second == other.second;
    }
};

//---------------------------------- PRIORITY QUEUE IMPLEMENTATION -----------------------//
template <typename T>
class PriorityQueue {
private:
    vector<T> heap;

//--------- BASIC LOGICS OF HEAP AS TAUGHT IN CLASS--------------------------//
    void heapify_up(int index) {
        if (index == 0) {
            return;
        }
        int parent_index = (index - 1) / 2;
        if (heap[index] > heap[parent_index]) {
            swap(heap[index], heap[parent_index]);
            heapify_up(parent_index);
        }
    }

    void heapify_down(int index) {
        int left_child = 2 * index + 1;
        int right_child = 2 * index + 2;
        int largest = index;

        if (left_child < heap.size() && heap[left_child] > heap[largest]) {
            largest = left_child;
        }
        if (right_child < heap.size() && heap[right_child] > heap[largest]) {
            largest = right_child;
        }

        if (largest != index) {
            swap(heap[index], heap[largest]);
            heapify_down(largest);
        }
    }

public:
    void push(const T& value) {
        heap.push_back(value);
        heapify_up(heap.size() - 1);
    }

    void pop() {
        if (heap.empty()) {
            return;
        }
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) {
            heapify_down(0);
        }
    }
    // the const at the end of function means it can't modify data inside it
    T top() const{
        if (heap.empty()) {
            cout << "Heap is empty!" << endl;
            return T(); // returning default value as function except something to return of datatype T
        }
        return heap[0];
    }

    bool empty() const {
        return heap.empty();
    }
    // size_t is unsigned integer which can store very large intger values 
    size_t size() const {
        return heap.size();
    }
};

//----------------------------------StringHashMap--------------------------------------//
template <typename Value>
class StringHashMap {
private:
    vector<vector<Pair<string, Value>>> buckets;
    size_t size_count;
    static const size_t BUCKET_COUNT = 10000; 
    // const is to make bucket count fix 

    // function to assign hashvalues(special index value for a string)
    size_t hash_function(const string& key) const {
        size_t hash_val = 0;
        for (char ch : key) {
            hash_val = (hash_val * 31 + ch) % BUCKET_COUNT;
        }
        return hash_val;
    }

public:
    StringHashMap() : size_count(0) {
        buckets.resize(BUCKET_COUNT);// making 10,000 empty vectors inside vector 
    }

    void insert(const string& key, const Value& value) {
        size_t index = hash_function(key);

        // if collisions are there than this loop helps
        for (auto& pair : buckets[index]) {
            if (pair.first == key) {
                pair.second = value;
                return;
            }
        }
        buckets[index].push_back({key, value});
        size_count++;
    }

    Value get(const string& key) {
        size_t index = hash_function(key);
        for (auto& pair : buckets[index]) {
            if (pair.first == key) {
                return pair.second;
            }
        }
        return nullptr;
    }

    vector<Pair<string, Value>> get_all_pairs() const {
        vector<Pair<string, Value>> all_pairs;
        for (const auto& bucket : buckets) {
            for (const auto& pair : bucket) {
                all_pairs.push_back(pair);
            }
        }
        return all_pairs;
    }
};

template <typename Value>
class IntHashMap {
private:
    vector<vector<Pair<int, Value>>> buckets;
    size_t size_count;
    static const size_t BUCKET_COUNT = 10000;

    // function to assign hashvalues(special index value for an int)
    size_t hash_function(int key) const {
        return (key % BUCKET_COUNT + BUCKET_COUNT) % BUCKET_COUNT;
    }

public:
    IntHashMap() : size_count(0) {
        buckets.resize(BUCKET_COUNT);
    }

    void insert(int key, const Value& value) {
        size_t index = hash_function(key);
        for (auto& pair : buckets[index]) {
            if (pair.first == key) {
                pair.second = value;
                return;
            }
        }
        buckets[index].push_back({key, value});
        size_count++;
    }

    Value get(int key) {
        size_t index = hash_function(key);
        for (auto& pair : buckets[index]) {
            if (pair.first == key) {
                return pair.second;
            }
        }
        return nullptr;
    }
    
    vector<Pair<int, Value>> get_all_pairs() const {
        vector<Pair<int, Value>> all_pairs;
        for (const auto& bucket : buckets) {
            for (const auto& pair : bucket) {
                all_pairs.push_back(pair);
            }
        }
        return all_pairs;
    }
};


struct TreeNode {
    int version_id;
    string content;
    string message;
    time_t created_timestamp;
    time_t snapshot_timestamp;

    TreeNode* parent;
    vector<TreeNode*> children;

    // Constructor
    TreeNode(int id, string text = "", string msg = "", TreeNode* par = nullptr) {
        version_id = id;
        content = text;
        message = msg;
        parent = par;
        created_timestamp = time(nullptr);
        snapshot_timestamp = 0; // Not a snapshot by default
    }

    // Destructor to free child nodes recursively
    ~TreeNode() {
        for (TreeNode* child : children) {
            delete child;
        }
    }
};

// ----------------- File Class ----------------- //

class File {
public:
    TreeNode* root;
    TreeNode* active_version;
    IntHashMap<TreeNode*> version_map;
    int total_versions;
    long long last_modified_timestamp;   

    File() {
        root = new TreeNode(0, "", "Initial Snapshot");
        active_version = root;
        version_map.insert(0, root);
        total_versions = 1;
        last_modified_timestamp = chrono::system_clock::now().time_since_epoch().count();  
    }

    ~File() {
        delete root;
    }

    void read() {
        cout << active_version->content << endl;
    }

    void insert(const string& new_content) {
        if (active_version->snapshot_timestamp != 0) {
            TreeNode* newNode = new TreeNode(total_versions,
                                             active_version->content + new_content,
                                             "",
                                             active_version);
            active_version->children.push_back(newNode);
            active_version = newNode;
            version_map.insert(total_versions, newNode);
            total_versions++;
        } else {
            active_version->content += new_content;
        }
        last_modified_timestamp = chrono::system_clock::now().time_since_epoch().count(); 
    }

    void update(const string& new_content) {
        if (active_version->snapshot_timestamp != 0) {
            TreeNode* newNode = new TreeNode(total_versions,
                                             new_content,
                                             "",
                                             active_version);
            active_version->children.push_back(newNode);
            active_version = newNode;
            version_map.insert(total_versions, newNode);
            total_versions++;
        } else {
            active_version->content = new_content;
        }
        last_modified_timestamp = chrono::system_clock::now().time_since_epoch().count();  
    }

    void snapshot(const string& msg) {
        active_version->message = msg;
        active_version->snapshot_timestamp = time(nullptr);
        last_modified_timestamp = chrono::system_clock::now().time_since_epoch().count();
    }

    void rollback(int versionID = -1) {
        if (versionID == -1) {
            if (active_version->parent != nullptr) {
                active_version = active_version->parent;
            } else {
                cout << "Already at root version, cannot rollback further!" << endl;
            }
        } else {
            if (version_map.get(versionID)) {
                active_version = version_map.get(versionID);
            } else {
                cout << "Invalid versionID!" << endl;
            }
        }
        last_modified_timestamp = chrono::system_clock::now().time_since_epoch().count(); 
    }

    void history() {
        cout << "Snapshots of file:" << endl;
        vector<Pair<int, TreeNode*>> all_versions = version_map.get_all_pairs();
        for (const auto& entry : all_versions) {
            TreeNode* node = entry.second;
            if (node->snapshot_timestamp != 0) {
                cout << "Version " << node->version_id
                          << " | Message: " << node->message
                          << " | Time: " << ctime(&(node->snapshot_timestamp));
            }
        }
    }
};

// ----------------- FileSystem Class -----------------
class FileSystem {
public:
    StringHashMap<File*> files;

    ~FileSystem() {
        vector<Pair<string, File*>> all_files = files.get_all_pairs();
        for (auto& pair : all_files) {
            delete pair.second;
        }
    }

    void create(const string& filename) {
        if (files.get(filename)) {
            cout << "File already exists!" << endl;
            return;
        }
        files.insert(filename, new File());
    }

    void insert(const string& filename, const string& content) {
        File* file = files.get(filename);
        if (file == nullptr) {
            cout << "File not found!" << endl;
            return;
        }
        file->insert(content);
    }

    void update(const string& filename, const string& content) {
        File* file = files.get(filename);
        if (file == nullptr) {
            cout << "File not found!" << endl;
            return;
        }
        file->update(content);
    }

    void snapshot(const string& filename, const string& msg) {
        File* file = files.get(filename);
        if (file == nullptr) {
            cout << "File not found!" << endl;
            return;
        }
        file->snapshot(msg);
    }

    void read(const string& filename) {
        File* file = files.get(filename);
        if (file == nullptr) {
            cout << "File not found!" << endl;
            return;
        }
        file->read();
    }

    void history(const string& filename) {
        File* file = files.get(filename);
        if (file == nullptr) {
            cout << "File not found!" << endl;
            return;
        }
        file->history();
    }

    void rollback(const string& filename, int versionID = -1) {
        File* file = files.get(filename);
        if (file == nullptr) {
            cout << "File not found!" << endl;
            return;
        }
        file->rollback(versionID);
    }

    void recent_files() {
        cout << "Recent Files (latest first):" << endl;
        PriorityQueue<Pair<long long, string>> temp_queue;  // time_t stamp is in long long data type 
        vector<Pair<string, File*>> all_files = files.get_all_pairs();
        for (auto& pair : all_files) {
            temp_queue.push({pair.second->last_modified_timestamp, pair.first});
        }
        while (!temp_queue.empty()) {
            cout << temp_queue.top().second << endl;
            temp_queue.pop();
        }
    }


    void biggest_trees() {
        cout << "Biggest Trees (by versions):" << endl;
        PriorityQueue<Pair<int, string>> temp_queue;
        vector<Pair<string, File*>> all_files = files.get_all_pairs();
        for (auto& pair : all_files) {
            temp_queue.push({pair.second->total_versions, pair.first});
        }
        while (!temp_queue.empty()) {
            cout << temp_queue.top().second << " | Versions: " << temp_queue.top().first << endl;
            temp_queue.pop();
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    FileSystem fs;
    string command;

    while (cin >> command) {
        if (command == "CREATE") {
            string filename;
            cin >> filename;
            fs.create(filename);
        }
        else if (command == "READ") {
            string filename;
            cin >> filename;
            fs.read(filename);
        }
        else if (command == "INSERT") {
            string filename, content;
            cin >> filename;
            getline(cin, content);
            if (!content.empty()) {
                fs.insert(filename, content.substr(1));
            }
        }
        else if (command == "UPDATE") {
            string filename, content;
            cin >> filename;
            getline(cin, content);
            if (!content.empty()) {
                fs.update(filename, content.substr(1));
            }
        }
        else if (command == "SNAPSHOT") {
            string filename, msg;
            cin >> filename;
            getline(cin, msg);
            if (!msg.empty()) {
                fs.snapshot(filename, msg.substr(1));
            }
        }
        else if (command == "ROLLBACK") {
            string filename;
            cin >> filename;
            int versionID = -1;
            if (cin.peek() != '\n') { // crazy feature thanks to this assignment I came to know 
                cin >> versionID;
            }
            fs.rollback(filename, versionID);
        }
        else if (command == "HISTORY") {
            string filename;
            cin >> filename;
            fs.history(filename);
        }
        else if (command == "RECENT") {
            string sub;
            cin >> sub;
            fs.recent_files();
        }
        else if (command == "BIGGEST") {
            string sub;
            cin >> sub;
            fs.biggest_trees();
        }
        else {
            cout << "Unknown command: " << command << endl;
        }
    }

    return 0;
}
