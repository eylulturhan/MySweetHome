#include "Observer.h"
#include <algorithm>

EventSubject::EventSubject() {
}

void EventSubject::attach(
    IObserver* observer) {

    if (observer == 0) {
        return;
    }

    std::vector<IObserver*>::iterator it =
        std::find(
            observers.begin(),
            observers.end(),
            observer);

    if (it == observers.end()) {
        observers.push_back(observer);
    }
}

void EventSubject::detach(
    IObserver* observer) {

    observers.erase(
        std::remove(
            observers.begin(),
            observers.end(),
            observer),
        observers.end());
}

void EventSubject::notify(
    const DeviceEvent& event) {

    std::vector<IObserver*> snapshot = observers;

    for (unsigned int i = 0;
         i < snapshot.size(); ++i) {

        if (std::find(
                observers.begin(),
                observers.end(),
                snapshot[i]) != observers.end()) {

            snapshot[i]->update(event);
        }
    }
}

int EventSubject::getObserverCount() const {
    return static_cast<int>(observers.size());
}
