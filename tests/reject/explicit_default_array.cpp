// error: would use explicit constructor
struct E { explicit E() {} };
int main() { E b[2]{}; }
