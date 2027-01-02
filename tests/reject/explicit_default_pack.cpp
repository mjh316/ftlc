// error: would use explicit constructor
struct E { template <class... U> explicit E(U&&...) {} };
int main() { E x{}; E b[2]{}; }
