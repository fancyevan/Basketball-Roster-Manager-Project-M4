// RosterList.cpp - Evan Broadus
// Linked-list operations, linear search, and recursive merge sort.
#include "RosterList.h"
#include <ostream>

RosterList::RosterList() : head(nullptr), tail(nullptr), size(0) {}

RosterList::~RosterList() {
    Clear();
}

std::size_t RosterList::GetSize() const {
    return size;
}

// Search by jersey number and return nullptr if the player is absent.
const Player* RosterList::FindPlayer(int jerseyNumber) const {
    // Linear search follows next pointers. Worst-case time is O(n).
    const Node* current = head;
    while (current != nullptr) {
        if (current->player.GetJerseyNumber() == jerseyNumber) {
            return &current->player;
        }
        current = current->next;
    }
    return nullptr;
}

// Append a player only if the jersey is free; a duplicate leaves the roster unchanged.
bool RosterList::AddPlayer(const Player& player) {
    if (FindPlayer(player.GetJerseyNumber()) != nullptr) {
        return false;
    }

    Node* newNode = new Node(player);
    if (head == nullptr) {
        head = newNode;
    }
    else {
        tail->next = newNode;
    }
    tail = newNode;
    ++size;
    // Linking at the tail is O(1); the earlier duplicate check is O(n).
    return true;
}

// Unlink the matching node. Removing the first or last player also changes
// which node the list must remember as its head or tail.
bool RosterList::RemovePlayer(int jerseyNumber) {
    Node* current = head;
    Node* previous = nullptr;
    while (current != nullptr) {
        if (current->player.GetJerseyNumber() == jerseyNumber) {
            if (previous == nullptr) {
                head = current->next;
            }
            else {
                previous->next = current->next;
            }
            if (current == tail) {
                tail = previous;
            }
            delete current;
            --size;
            return true;
        }
        previous = current;
        current = current->next;
    }
    return false;
}

// Find the player by jersey so new totals are applied to the correct record.
bool RosterList::UpdatePlayerStats(int jerseyNumber, int points,
    int rebounds, int assists) {
    Node* current = head;
    while (current != nullptr) {
        if (current->player.GetJerseyNumber() == jerseyNumber) {
            current->player.UpdateStats(points, rebounds, assists);
            return true;
        }
        current = current->next;
    }
    return false;
}

// Print players in their current list order, including after a sort.
void RosterList::Display(std::ostream& output) const {
    if (head == nullptr) {
        output << "The roster is empty.\n";
        return;
    }
    const Node* current = head;
    while (current != nullptr) {
        // Polymorphism: call Player's display through the abstract base type.
        const TeamMember& member = current->player;
        member.Display(output);
        output << '\n';
        current = current->next;
    }
}

// Reorder the existing nodes and restore the tail for the next roster addition.
void RosterList::SortByStat(RosterStat stat) {
    head = MergeSort(head, stat);

    tail = head;
    while (tail != nullptr && tail->next != nullptr) {
        tail = tail->next;
    }
}

// Custom merge sort: split the list until each half has at most one player.
// Sort both halves by the same statistic before joining their links.
RosterList::Node* RosterList::MergeSort(Node* first, RosterStat stat) {
    // Recursion base case: an empty list or one player is already sorted.
    if (first == nullptr || first->next == nullptr) {
        return first;
    }

    Node* slow = first;
    Node* fast = first->next;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    Node* secondHalf = slow->next;
    slow->next = nullptr;

    // Divide, recursively sort both halves, then combine their node links.
    Node* left = MergeSort(first, stat);
    Node* right = MergeSort(secondHalf, stat);
    return Merge(left, right, stat);
}

// Take the higher selected total first. On a tie, take the lower jersey number.
RosterList::Node* RosterList::Merge(Node* left, Node* right, RosterStat stat) {
    if (left == nullptr) {
        return right;
    }
    if (right == nullptr) {
        return left;
    }

    Node* mergedHead = nullptr;
    Node* mergedTail = nullptr;
    while (left != nullptr && right != nullptr) {
        Node* selected = nullptr;
        const int leftTotal = left->player.GetStat(stat);
        const int rightTotal = right->player.GetStat(stat);
        const bool takeLeft = leftTotal > rightTotal ||
            (leftTotal == rightTotal && left->player.GetJerseyNumber() <=
                right->player.GetJerseyNumber());

        if (takeLeft) {
            selected = left;
            left = left->next;
        }
        else {
            selected = right;
            right = right->next;
        }
        if (mergedHead == nullptr) {
            mergedHead = selected;
        }
        else {
            mergedTail->next = selected;
        }
        mergedTail = selected;
    }
    // The merge uses a loop, so recursive stack depth stays O(log n).
    mergedTail->next = (left != nullptr) ? left : right;
    return mergedHead;
}

// Release every node owned by the list and leave it ready to use again.
void RosterList::Clear() {
    while (head != nullptr) {
        Node* oldHead = head;
        head = head->next;
        delete oldHead;
    }
    tail = nullptr;
    size = 0;
}
