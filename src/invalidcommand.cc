export module invalidcommand;

import <stdexcept>;
import <string>;

using namespace std;
export class InvalidCommand : public runtime_error {
    public:
        InvalidCommand(const string &message) : runtime_error{message} {}
};
