module invalidcommand;

import <stdexcept>;
import <string>;

using namespace std;

InvalidCommand::InvalidCommand(const string &message) : runtime_error{message} {}
