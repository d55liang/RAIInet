export module invalidcommand;

import <stdexcept>;
import <string>;

export class InvalidCommand : public std::runtime_error {
    public:
        InvalidCommand(const std::string &message) : std::runtime_error{message} {}
};
