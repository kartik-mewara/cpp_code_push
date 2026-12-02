#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
using namespace std;

// ===== चार shared चीज़ें =====
queue<int> q;            // counter (box): यहाँ dishes रखी जाती हैं
mutex m;                 // counter का ताला: एक समय में एक ही आदमी counter छुए
condition_variable cv;   // घंटी: chef dish रखकर घंटी बजाता है
bool done = false;       // board: chef यहाँ लिखता है "आज का काम खत्म"

// ===== Producer = Chef =====
void producer() {
    for (int i = 1; i <= 5; i++) {          // chef को 5 dishes बनानी हैं
        {
            lock_guard<mutex> lock(m);      // 1. counter पर ताला लगाया
            q.push(i);                      // 2. dish counter पर रखी
            cout << "Chef ne dish rakhi: " << i << "\n";
        }                                   // 3. } आते ही ताला अपने-आप खुला
        cv.notify_one();                    // 4. घंटी बजाई: "waiter, dish तैयार है"
    }

    {
        lock_guard<mutex> lock(m);          // ताला लगाकर
        done = true;                        // board पर लिखा: "काम खत्म"
    }
    cv.notify_one();                        // आख़िरी घंटी, ताकि waiter को पता चले कि अब घर जाना है
}

// ===== Consumer = Waiter =====
void consumer() {
    while (true) {                          // Line 1: waiter पूरे दिन काम करता है
        unique_lock<mutex> lock(m);         // Line 2: counter पर ताला
                                            // (unique_lock, क्योंकि सोते समय ताला खोलना पड़ता है)

        cv.wait(lock, [] { return !q.empty() || done; });
                                            // Line 3: waiter यहीं बैठा रहता है।
                                            // dish नहीं है और "खत्म" भी नहीं लिखा → ताला खोलकर सो जाओ
                                            // घंटी बजी → उठो, ताला लगाओ, counter फिर देखो
                                            // dish है या "खत्म" लिखा है → तभी आगे बढ़ो

        if (q.empty() && done) break;       // Line 4: counter खाली + "खत्म" लिखा → घर जाओ (loop से बाहर)

        int value = q.front();              // Line 5: सबसे पहले रखी dish उठाई
        q.pop();                            // Line 6: dish counter से हटाई

        lock.unlock();                      // Line 7: ताला खोला, ताकि chef अगली dish रख सके
        cout << "Waiter ne dish parosi: " << value << "\n";   // आराम से dish परोसी
    }
}

// ===== main =====
int main() {
    thread waiter(consumer);   // waiter को काम पर लगाया
    thread chef(producer);     // chef को काम पर लगाया

    chef.join();               // chef का काम खत्म होने का इंतज़ार
    waiter.join();             // waiter के घर जाने का इंतज़ार

    cout << "Restaurant band\n";
}