

class Box {
private:
    int l, b, h;

public:
    // Default constructor: initializes l, b, h to 0
    Box() : l(0), b(0), h(0) {}

    // Parameterized constructor
    Box(int length, int breadth, int height) : l(length), b(breadth), h(height) {}

    // Copy constructor
    Box(const Box& B) : l(B.l), b(B.b), h(B.h) {}

    int getLength() const {
        return l;
    }

    int getBreadth() const {
        return b;
    }

    int getHeight() const {
        return h;
    }

    long long CalculateVolume() const {
        return static_cast<long long>(l) * b * h;
    }

    // Overload operator < for comparing *this (A) with B
    bool operator<(const Box& B) const {
        if (l < B.l) {
            return true;
        }
        if (l == B.l && b < B.b) {
            return true;
        }
        if (l == B.l && b == B.b && h < B.h) {
            return true;
        }
        return false;
    }

    // Overload operator << to print l, b, h separated by spaces
    friend ostream& operator<<(ostream& out, const Box& B) {
        out << B.l << " " << B.b << " " << B.h;
        return out;
    }
};

