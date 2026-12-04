module subject;
import <vector>;
import observer;
import <string>;


using namespace std;


Subject::~Subject() {}


void Subject::attach(Observer *o) {
    for (auto ob: observers) { if (ob == o) return; }
    observers.emplace_back(o);
}


void Subject::detach(Observer *o) {
    for (auto it = observers.begin(); it != observers.end(); ++it) {
        if (*it == o) { observers.erase(it); break; }
    }
}


void Subject::notifyObservers() {
    for (auto &o: observers) o->notify();
}
