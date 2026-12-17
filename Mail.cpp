#include <iostream>
#include <string>
#include <map>
#include <deque>
#include <memory>
#include <stdexcept>

using namespace std;

class MessageService;

class Message {
protected:
    string sender;
    string recipient;
    string text;

public:
    Message(string sender, string recipient, string text)
        : sender(move(sender)),
          recipient(move(recipient)),
          text(move(text)) {}

    virtual ~Message() = default;

    virtual string type() const = 0;
    virtual double cost() const = 0;

    const string& get_recipient() const { return recipient; }
};

class Email : public Message {
private:
    string subject;

public:
    Email(string sender, string recipient, string text, string subject)
        : Message(move(sender), move(recipient), move(text)),
          subject(move(subject)) {}

    string type() const override {
        if (text.size() <= 30) return "tiny message";
        if (text.size() <= 100) return "small message";
        if (text.size() <= 250) return "medium message";
        if (text.size() <= 500) return "big message";
        if (text.size() <= 1000) return "giant message";
        if (text.size() <= 10000) return "colossal message";
        return "colossal message";
    }

    double cost() const override {
        return text.size() * 0.01;
    }

    string preview() const {
        return subject + " " + text.substr(0, 20) + "...";
    }
};

class Letter : public Message {
private:
    string address;

public:
    Letter(string sender, string recipient, string text, string address)
        : Message(std::move(sender), std::move(recipient), std::move(text)),
          address(std::move(address)) {}

    string type() const override {
        if (text.size() <= 30) return "tiny message";
        if (text.size() <= 100) return "small message";
        if (text.size() <= 250) return "medium message";
        if (text.size() <= 500) return "big message";
        if (text.size() <= 1000) return "giant message";
        if (text.size() <= 10000) return "colossal message";
        return "colossal message";
    }

    double cost() const override {
        return text.size() * 0.01;
    }
};

class User {
private:
    string name;
    map<string, shared_ptr<Message>> inbox;
    int next_id = 1;

public:
    explicit User(string name) : name(std::move(name)) {}

    const string& get_name() const { return name; }
    size_t inbox_size() const { return inbox.size(); }

    void send_message(MessageService& service, shared_ptr<Message> message) {
        (void)service;
        (void)message;
    }

    void receive(shared_ptr<Message> message) {
        if (!message) throw invalid_argument("Message is null");
        inbox.emplace(to_string(next_id++), std::move(message));
    }
};

class MessageService {
private:
    deque<shared_ptr<Message>> message_queue;
    map<string, shared_ptr<User>> users;

public:
    void add_user(shared_ptr<User> user) {
        if (!user) throw invalid_argument("User is null");
        users.emplace(user->get_name(), std::move(user));
    }

    void enqueue(shared_ptr<Message> message) {
        if (!message) throw invalid_argument("Message is null");
        if (users.find(message->get_recipient()) == users.end()) {
            throw invalid_argument("Recipient not found");
        }
        message_queue.push_back(std::move(message));
    }

    size_t pending_count() const {
        return message_queue.size();
    }

    double total_cost() const {
        double sum = 0.0;
        for (const auto& msg : message_queue) sum += msg->cost();
        return sum;
    }

    void deliver_next() {
        if (message_queue.empty()) throw runtime_error("Queue is empty");
        auto msg = message_queue.front();
        message_queue.pop_front();

        auto it = users.find(msg->get_recipient());
        if (it == users.end()) throw runtime_error("Recipient not found");

        it->second->receive(std::move(msg));
    }
};
