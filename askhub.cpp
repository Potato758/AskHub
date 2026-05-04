#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <format>
#include <ranges>
#include <algorithm>
//using namespace std;

struct user {
	int id;
	std::string username;
	std::string password;
	std::string name;
	bool allow_anon;

	friend std::ostream& operator<<(std::ostream& os, const user& u) {
		os << u.id << '|' << u.username << '|' << u.password << '|'
			<< u.name << '|' << (u.allow_anon ? "1" : "0") << '\n';
		return os;
	}

	friend std::istream& operator>>(std::istream& is, user& u) {
		std::string line;
		if (!std::getline(is, line) || line.empty()) return is;

		std::stringstream ss(line);
		std::string token;

		std::getline(ss, token, '|'); u.id = std::stoi(token);
		std::getline(ss, u.username, '|');
		std::getline(ss, u.password, '|');
		std::getline(ss, u.name, '|');
		std::getline(ss, token, '|'); u.allow_anon = (token == "1");

		return is;
	}
};

struct question {
	int id;
	int from;
	int to;
	bool anon;
	bool answered;
	std::string text;
	std::string answer = "not_answered_yet";

	friend std::ostream& operator<<(std::ostream& os, const question& q) {
		os << q.id << '|'
			<< q.from << '|'
			<< q.to << '|'
			<< (q.anon ? "1" : "0") << '|'
			<< (q.answered ? "1" : "0") << '|'
			<< q.text << '|'
			<< q.answer << '\n';
		return os;
	}

	friend std::istream& operator>>(std::istream& is, question& q) {
		std::string line;
		if (!std::getline(is, line) || line.empty()) return is;

		std::stringstream ss(line);
		std::string token;

		std::getline(ss, token, '|'); q.id = std::stoi(token);
		std::getline(ss, token, '|'); q.from = std::stoi(token);
		std::getline(ss, token, '|'); q.to = std::stoi(token);
		std::getline(ss, token, '|'); q.anon = (token == "1");
		std::getline(ss, token, '|'); q.answered = (token == "1");
		std::getline(ss, q.text, '|');
		std::getline(ss, q.answer, '|');

		return is;
	}
};

template <typename T>
constexpr std::vector<T> read_data(const std::string& path) {
	std::ifstream handle(path);
	std::vector<T> data;
	T item;

	while (handle >> item) {
		data.push_back(item);
	}

	return data;
}

template <typename T>
void write_data(const std::string& path,const T& item) {
	std::ofstream handle(path,std::ios::app);
	handle << item;
	
}

template <size_t size>
int menu(const std::array<std::string,size>& options) {
	int choice;
	std::cout << "Menu:\n";
	for (int i : std::views::iota(0,(int)size)) {
		std::cout << std::format("\t{}- {} \n", i+1, options[i]);
	}
	std::cout << std::format("\nEnter number in range 1 - {}: ", size);
	std::cin >> choice;

	if (std::cin.fail() || choice < 1 || choice > size) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Invalid input.\n\n";
		return menu(options);
	}
	return choice;
	
}

user login(const std::vector<user>& users) {
	std::cout << "Enter username & password: ";
	std::string username, password;
	std::cin >> username >> password;
	auto it = std::ranges::find_if(users, [username, password](const user& _)
							{return _.username == username && _.password == password; });
	if (it == users.end()) {
		std::cout << "Invalid username or password. Try again.\n\n";
		return login(users);
	}
	return *it;
}

user signup(const std::string& path,std::vector<user>& users) {
	std::string username, password , name;
	bool allow_anon;
	std::cout << "Enter username (no spaces): ";
	std::cin >> username;
	if (std::ranges::find_if(users, [username](const user& _)
			{return _.username == username; }) != users.end())
	{
		std::cout << "This username is already used. Choose another one\n\n";
		return signup(path,users);
	}
	std::cout << "Enter password (no spaces): ";
	std::cin >> password;
	std::cout << "Enter your name (no spaces): ";
	std::cin >> name;
	std::cout << "Allow anonymous questions? (1 for yes & 0 for no): ";
	std::cin >> allow_anon;
	user new_user = { (int)users.size(),username,password,name,allow_anon };
	users.push_back(new_user);
	std::ofstream handle(path, std::ios::app);
	handle << *(users.end() - 1);
	return new_user;
}

void print_to_user(const user user, const std::vector<question>& questions) {
	for (const question& question : questions) {
		if (question.to == user.id) {
			std::cout << std::format("Question id ({0}) {1}\tQuestion: {2}\n", question.id, (question.anon ? "\t\t" : std::format("from user id ({})", question.from)), question.text)
				<< (question.answered ? std::format("\tAnswer: {}\n\n", question.answer) : "");
		}
	}
}

void print_from_user(const user user, const std::vector<question>& questions) {
	for (const question& _ : questions) {
		if (_.from == user.id) {
			std::cout << std::format("Question id ({0}) to user id ({1})\tQuestion: {2} {3}\n", _.id,  _.to, _.text,(_.anon?"[Anonymous]":"[Public]"))
				<< (_.answered ? std::format("\tAnswer: {}\n\n", _.answer) : "");
		}
		std::cout << '\n';
	}
}

void save_questions(const std::vector<question>& questions) {
	std::ofstream file("questions.txt", std::ios::trunc);

	for (const auto& q : questions) {
		file << q;
	}
}

void answer_question(const user& current_user, std::vector<question>& questions) {
	std::cout << "\n=== Answer Question ===\n\n";

	bool has_questions = false;
	std::cout << "Your Questions:\n\n";

	for (const auto& q : questions) {
		if (q.to == current_user.id) {
			has_questions = true;
			std::cout << "ID: " << q.id
				<< (q.anon ? "  [Anonymous]" : "  [From user id: " + std::to_string(q.from) + "]")
				<< "\n   Q: " << q.text << "\n";

			if (q.answered)
				std::cout << "   A: " << q.answer << "\n";
			else
				std::cout << "   Status: Not Answered Yet\n";

			std::cout << "------------------------------------\n";
		}
	}

	if (!has_questions) {
		std::cout << "You have no questions yet.\n";
		return;
	}

	int qid;
	std::cout << "\nEnter Question ID to answer (0 to cancel): ";
	std::cin >> qid;
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

	if (qid == 0) return;

	// Find the question
	auto it = std::ranges::find_if(questions, [&](const question& q) {
		return q.id == qid && q.to == current_user.id;
		});

	if (it == questions.end()) {
		std::cout << "Invalid Question ID!\n";
		return;
	}

	question& selected = *it;

	// === NEW: Warning for already answered questions ===
	if (selected.answered) {
		std::cout << "\nWARNING: This question is already answered!\n";
		std::cout << "Current Answer: " << selected.answer << "\n\n";
		std::cout << "Are you sure you want to update the answer? (1 = Yes, 0 = No): ";

		int confirm;
		std::cin >> confirm;
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

		if (confirm != 1) {
			std::cout << "Cancelled. Returning to menu...\n";
			return;                    // Returns to main menu
		}
	}

	// Proceed to write / update answer
	std::cout << "\nQuestion: " << selected.text << "\n\n";
	std::cout << "Enter your answer:\n";
	std::getline(std::cin, selected.answer);

	selected.answered = true;

	std::cout << "\nAnswer saved successfully!\n";

	save_questions(questions);
}

void delete_question(const user& current_user, std::vector<question>& questions) {
	std::cout << "\n=== Delete Question ===\n\n";

	// Filter and show only questions asked by current user
	bool has_questions = false;
	std::cout << "Your Sent Questions:\n\n";

	for (const auto& q : questions) {
		if (q.from == current_user.id) {
			has_questions = true;
			std::cout << "ID: " << q.id
				<< (q.anon ? "  [Anonymous to user " + std::to_string(q.to) + "]"
					: "  [To: " + std::to_string(q.to) + "]")
				<< "\n   Q: " << q.text << "\n";

			if (q.answered)
				std::cout << "   A: " << q.answer << "\n";
			else
				std::cout << "   Status: Not Answered Yet\n";

			std::cout << "------------------------------------\n";
		}
	}

	if (!has_questions) {
		std::cout << "You haven't asked any questions yet.\n";
		return;
	}

	int qid;
	std::cout << "\nEnter Question ID to delete (0 to cancel): ";
	std::cin >> qid;
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

	if (qid == 0) return;

	// Find the question
	auto it = std::ranges::find_if(questions, [&](const question& q) {
		return q.id == qid && q.from == current_user.id;
		});

	if (it == questions.end()) {
		std::cout << "Invalid Question ID or not your question!\n";
		return;
	}

	const question& selected = *it;

	// Confirmation
	std::cout << "\nAre you sure you want to delete this question?\n";
	std::cout << "Q: " << selected.text << "\n";
	std::cout << "This action cannot be undone.\n\n";
	std::cout << "Confirm delete? (1 = Yes, 0 = No): ";

	int confirm;
	std::cin >> confirm;
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

	if (confirm != 1) {
		std::cout << "Deletion cancelled.\n";
		return;
	}

	// Delete the question
	questions.erase(it);

	std::cout << "Question deleted successfully!\n";

	save_questions(questions);
} 

void print_all_users(const std::vector<user>& users, const user& current_user) {
	std::cout << "\nSystem Users:\n\n";

	for (const auto& u : users) {
		std::cout << "ID: " << u.id
			<< " | " << u.name
			<< " (@" << u.username << ") ";
		if (u.id == current_user.id) {
			std::cout << "[You]";
		}
		else if (u.allow_anon) {
			std::cout << "[Accepts Anonymous]";
		}
		else {
			std::cout << "[No Anonymous]";
		}
		std::cout << "\n";
	}
	std::cout << "\n";
	



}

void print_all_questions(const std::vector<question>& questions) {

	std::cout << "\n=== Global Feed ===\n\n";

	if (questions.empty()) {
		std::cout << "No questions yet.\n";
		return;
	}

	for (const auto& q : questions) {
		std::cout << std::format("Question id ({0}) to user id ({1}) | ", q.id, q.to);

		// Show from
		if (q.anon) {
			std::cout << "From: Anonymous\n";
		}
		else {
			std::cout << std::format("From user id ({})\n", q.from);
		}

		std::cout << std::format("Question: {}\n", q.text);

		if (q.answered) {
			std::cout << std::format("Answer: {}\n", q.answer);
		}
		else {
			std::cout << "Not answered yet\n";
		}
		std::cout << '\n';
	}
}

void ask_question(const user& current_user, const std::vector<user>& users, std::vector<question>& questions) {

	std::cout << "\n=== Ask a New Question ===\n\n";


	print_all_users(users, current_user);

	int target_id;
	std::cout << "Enter User ID you want to ask (0 to cancel): ";
	std::cin >> target_id;
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

	if (target_id == 0) return;

	if (target_id == current_user.id) {
		std::cout << "You can't ask questions to yourself!\n";
		return;
	}
	// Find target user
	auto target_it = std::ranges::find_if(users, [target_id](const user& u) {
		return u.id == target_id;
		});


	if (target_it == users.end()) {
		std::cout << "User with ID " << target_id << " not found!\n";
		return;
	}

	const user& target = *target_it;

	bool is_anon = false;

	// Only show anonymous option if the target user allows it
	if (target.allow_anon) {
		std::cout << "Ask anonymously? (1 = Yes, 0 = No): ";
		std::cin >> is_anon;
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}
	else {
		std::cout << "Note: This user does not accept anonymous questions. Your question will be public.\n";
		is_anon = false;
	}

	// Get question text
	std::string question_text;
	std::cout << "\nEnter your question:\n";
	std::getline(std::cin, question_text);

	if (question_text.empty()) {
		std::cout << "Question cannot be empty!\n";
		return;
	}

	// Create and save new question
	question new_q{
		.id = (int)questions.size() + 1,
		.from = current_user.id,
		.to = target.id,
		.anon = is_anon,
		.answered = false,
		.text = question_text,
		.answer = "not_answered_yet"
	};

	questions.push_back(new_q);
	save_questions(questions);

	std::cout << "\Question sent successfully!\n";
}



int main() {
	std::vector<user> users = read_data<user>("users.txt");
	std::vector<question> questions = read_data<question>("questions.txt");
	bool exit = false;

	while (!exit) {
		int choice = menu(std::array<std::string, 2>{ "Log in", "Sign up" });

		user current_user;

		if (choice == 1) {
			current_user = login(users);
		}
		else {
			current_user = signup("users.txt", users);
		}

		std::cout << "Logged in successfully as: " << current_user.name << "\n\n";

		bool logged_in = true;

		while (logged_in) {
			choice = menu(std::array<std::string, 9>{
				"Print Questions to me",
					"Print Questions from me",
					"Answer Question",
					"Delete Question",
					"Ask Question",
					"List System Users",
					"Feed",
					"Logout",
					"Exit"
			});

			switch (choice) {
			case 1:
				print_to_user(current_user, questions);
				break;
			case 2:
				print_from_user(current_user, questions);
				break;
			case 3:
				answer_question(current_user, questions);
				break;
			case 4:
				delete_question(current_user, questions);
				break;
			case 5:
				ask_question(current_user, users, questions);
				break;
			case 6:
				print_all_users(users, current_user);
				break;
			case 7:
				print_all_questions(questions);
				break;
			case 8:  
				std::cout << "\nLogged out successfully.\n\n";
				logged_in = false;
				break;
			case 9:
				return 0;
				break;
			}
		}
	}

	return 0;
}
