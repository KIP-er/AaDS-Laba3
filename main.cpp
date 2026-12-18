import std;

struct node {
	node* prev = nullptr;
	node* next = nullptr;
	int value = 0;
	node(int val) : value(val) {}
};

struct stats {
	std::size_t comparison_count = 0;
	std::size_t copy_count = 0;
	stats() = default;
	stats(std::size_t cn_c, std::size_t cy_c) : comparison_count(cn_c), copy_count(cy_c) {}
};

std::ostream& operator<<(std::ostream& os, const std::vector<int>& vec) {
	os << "[";
	for (std::size_t i = 0; i < vec.size(); ++i) {
		if (i > 0) {
			os << ", ";
		}
		os << vec[i];
	}
	os << "]";
	return os;
}

stats bubble_sort(std::vector<int>& vec) {
	std::size_t cn_c = 0;
	std::size_t cy_c = 0;
	int size = static_cast<int>(vec.size());
	node* head = nullptr;
	node* cur = head;
	if (vec.empty()) {
		return stats(cn_c, cy_c);
	}
	for (int i = 0; i < size; ++i) {
		node* new_node = new node(vec[i]);
		if (i == 0) {
			head = new_node;
			cur = head;
			head->prev = head;
			head->next = head;
			continue;
		}
		new_node->prev = cur;
		cur->next = new_node;
		new_node->next = head;
		head->prev = new_node;
		cur = new_node;
	}
	bool sorted = 1;
	int pass = 0;
	do {
		node* tmp = head;
		sorted = 0;
		for (int j = 0; j < size - 1 - pass; ++j) {
			node* next_node = tmp->next;
			++cn_c;
			if (tmp->value > next_node->value) {
				sorted = 1;
				if (size == 2) {
					head = next_node;
				}
				else {
					if (tmp == head) {
						head = next_node;
					}
					node* prev_node = tmp->prev;
					node* after_node = next_node->next;
					prev_node->next = next_node;
					next_node->prev = prev_node;
					after_node->prev = tmp;
					tmp->next = after_node;
					next_node->next = tmp;
					tmp->prev = next_node;
				}
				cy_c += 3;
			}
			else {
				tmp = tmp->next;
			}
		}
		++pass;
	} while (sorted);
	node* temp = head;
	for (int i = 0; i < size; ++i) {
		vec[i] = temp->value;
		node* del = temp;
		temp = temp->next;
		delete del;
	}
	return stats(cn_c, cy_c);
}

stats shaker_sort(std::vector<int>& vec) {
	int size = static_cast<int>(vec.size());
	std::size_t cn_c = 0;
	std::size_t cy_c = 0;
	if (vec.empty()) {
		return stats(cn_c, cy_c);
	}
	int left = 0;
	int right = size - 1;
	while (left < right) {
		bool sorted = 0;
		for (int i = left; i < right; ++i) {
			++cn_c;
			if (vec[i] > vec[i + 1]) {
				int temp = vec[i];
				vec[i] = vec[i + 1];
				vec[i + 1] = temp;
				sorted = 1;
				cy_c += 3;
			}
		}
		--right;
		if (sorted == 0) {
			break;
		}
		sorted = 0;
		for (int i = right; i > left; --i) {
			++cn_c;
			if (vec[i] < vec[i - 1]) {
				int temp = vec[i];
				vec[i] = vec[i - 1];
				vec[i - 1] = temp;
				sorted = 1;
				cy_c += 3;
			}
		}
		++left;
		if (sorted == 0) {
			break;
		}
	}
	return stats(cn_c, cy_c);
}

stats natural_two_way_merge_sort(std::vector<int>& vec) {
	int size = static_cast<int>(vec.size());
	std::size_t cn_c = 0;
	std::size_t cy_c = 0;
	if (vec.empty() || size == 1) {
		return stats(cn_c, cy_c);
	}
	std::vector<int> a = vec;
	cy_c += a.size();
	while (true) {
		std::vector<int> b;
		std::vector<int> c;
		b.reserve(size);
		c.reserve(size);
		std::vector<int> b_sizes;
		std::vector<int> c_sizes;

		std::size_t sequence_count = 0;
		for (int i = 0; i < size;) {
			int j = i;
			while (j < size - 1) {
				++cn_c;
				if (a[j] <= a[j + 1]) {
					++j;
				}
				else {
					break;
				}
			}
			int len = j - i + 1;
			if (sequence_count % 2 == 0) {
				b.insert(b.end(), a.begin() + i, a.begin() + j + 1);
				b_sizes.push_back(len);
			}
			else {
				c.insert(c.end(), a.begin() + i, a.begin() + j + 1);
				c_sizes.push_back(len);
			}
			cy_c += static_cast<std::size_t>(len);
			++sequence_count;
			i = j + 1;
		}

		std::vector<int> merged;
		merged.reserve(size);
		int b_index = 0;
		int c_index = 0;
		int max_count_sequence = static_cast<int>(b_sizes.size() > c_sizes.size() ? b_sizes.size() : c_sizes.size());
		for (int sequence = 0; sequence < max_count_sequence; ++sequence) {
			bool has_b = sequence < static_cast<int>(b_sizes.size());
			bool has_c = sequence < static_cast<int>(c_sizes.size());
			if (has_b && has_c) {
				int b_index_end = b_index + b_sizes[sequence];
				int c_index_end = c_index + c_sizes[sequence];
				while (b_index < b_index_end && c_index < c_index_end) {
					++cn_c;
					if (b[b_index] <= c[c_index]) {
						merged.push_back(b[b_index]);
						++b_index;
					}
					else {
						merged.push_back(c[c_index]);
						++c_index;
					}
					++cy_c;
				}
				while (b_index < b_index_end) {
					merged.push_back(b[b_index]);
					++b_index;
					++cy_c;
				}
				while (c_index < c_index_end) {
					merged.push_back(c[c_index]);
					++c_index;
					++cy_c;
				}
			}
			else if (has_b) {
				int b_index_end = b_index + b_sizes[sequence];
				while (b_index < b_index_end) {
					merged.push_back(b[b_index]);
					++b_index;
					++cy_c;
				}
			}
			else if (has_c) {
				int c_index_end = c_index + c_sizes[sequence];
				while (c_index < c_index_end) {
					merged.push_back(c[c_index]);
					++c_index;
					++cy_c;
				}
			}
		}
		cy_c += merged.size();
		a = merged;
		if (sequence_count == 1) {
			vec = a;
			cy_c += a.size();
			return stats(cn_c, cy_c);
		}
	}
}

stats run_sort(int sort_type, std::vector<int>& vec) {
	if (sort_type == 0) {
		return bubble_sort(vec);
	}
	if (sort_type == 1) {
		return shaker_sort(vec);
	}
	return natural_two_way_merge_sort(vec);
}

void print_menu() {
	std::cout << "\n====== Sorting Menu (Variant 8) ======\n";
	std::cout << "[1]  Default constructor (empty vector)\n";
	std::cout << "[2]  Copy constructor (copy another vector)\n";
	std::cout << "[3]  Random-fill constructor (dimension, lower/upper bounds, seed)\n";
	std::cout << "[4]  Assignment operator= (copy another vector into selected vector)\n";
	std::cout << "[5]  Enter vector manually\n";
	std::cout << "[6]  Bubble Sort (doubly linked list)\n";
	std::cout << "[7]  Shaker Sort\n";
	std::cout << "[8]  Natural Two-Way Merge Sort\n";
	std::cout << "[9]  Print the vector\n";
	std::cout << "[10] Compare all three sorts on copies\n";
	std::cout << "[11] Assignment 2: run experiments and save CSV\n";
	std::cout << "[12] Exit\n";
	std::cout << "======================================\n";
	std::cout << "Your choice: ";
}

int read_slot() {
	int slot = 0;
	while (true) {
		std::cout << "Choose vector (1 or 2): ";
		if (std::cin >> slot && (slot == 1 || slot == 2)) {
			return slot - 1;
		}
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Please enter 1 or 2.\n";
	}
}

int read_value(const char* prompt) {
	int value{};
	while (true) {
		std::cout << prompt << ": ";
		if (std::cin >> value) {
			return value;
		}
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Invalid input, please try again.\n";
	}
}

std::size_t read_size(const char* prompt) {
	long long size = 0;
	while (true) {
		std::cout << prompt;
		if (std::cin >> size && size >= 0) {
			return static_cast<std::size_t>(size);
		}
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "The value must be a non-negative integer.\n";
	}
}

unsigned int read_seed(const char* prompt) {
	long long seed = 0;
	while (true) {
		std::cout << prompt;
		if (std::cin >> seed && seed >= 0 &&
			static_cast<unsigned long long>(seed) <= std::numeric_limits<unsigned int>::max()) {
			return static_cast<unsigned int>(seed);
		}
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "The seed must be a non-negative integer in the unsigned int range.\n";
	}
}

void experiment() {
	const int count_random_arrays = 100;
	const int size_arrays[12] = { 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 25000, 50000 };
	const char* sort_names[3] = { "Bubble Sort", "Shaker Sort", "Natural Two-Way Merge Sort" };
	unsigned int seed = read_seed("Enter seed for random arrays: ");
	std::mt19937 engine(seed);
	std::uniform_int_distribution<int> dist(-10000, 10000);
	std::ofstream file("results.csv");
	if (!file) {
		std::cout << "Cannot create results.csv\n";
		return;
	}
	file << "size,case,algorithm,cn_c,cy_c\n";
	file << std::fixed << std::setprecision(2);

	for (int size_index = 0; size_index < 12; ++size_index) {
		int size = size_arrays[size_index];
		std::size_t comparison_sums[3] = {};
		std::size_t copy_sums[3] = {};
		for (int array_index = 0; array_index < count_random_arrays; ++array_index) {
			std::vector<int> random_array(static_cast<std::size_t>(size));
			for (int& value : random_array) {
				value = dist(engine);
			}
			for (int sort_type = 0; sort_type < 3; ++sort_type) {
				std::vector<int> temp = random_array;
				stats result = run_sort(sort_type, temp);
				comparison_sums[sort_type] += result.comparison_count;
				copy_sums[sort_type] += result.copy_count;
			}
		}
		for (int sort_type = 0; sort_type < 3; ++sort_type) {
			double average_comparisons = static_cast<double>(comparison_sums[sort_type]) / count_random_arrays;
			double average_copies = static_cast<double>(copy_sums[sort_type]) / count_random_arrays;
			file << size << ",random," << sort_names[sort_type] << "," << average_comparisons << "," << average_copies << '\n';
		}

		std::vector<int> sorted_array(static_cast<std::size_t>(size));
		std::vector<int> reversed_array(static_cast<std::size_t>(size));
		for (int i = 0; i < size; ++i) {
			sorted_array[static_cast<std::size_t>(i)] = i;
			reversed_array[static_cast<std::size_t>(i)] = size - i - 1;
		}
		for (int sort_type = 0; sort_type < 3; ++sort_type) {
			std::vector<int> temp_sorted = sorted_array;
			stats sorted_result = run_sort(sort_type, temp_sorted);
			file << size << ",sorted," << sort_names[sort_type] << "," << sorted_result.comparison_count << "," << sorted_result.copy_count << '\n';
			std::vector<int> temp_reversed = reversed_array;
			stats reversed_result = run_sort(sort_type, temp_reversed);
			file << size << ",reversed," << sort_names[sort_type] << "," << reversed_result.comparison_count << "," << reversed_result.copy_count << '\n';
		}
		std::cout << "Completed array size " << size << '\n';
	}
	file.close();
	std::cout << "Results saved to results.csv\n";
}

void run_menu() {
	std::vector<int> vectors[2];
	bool created[2] = { false, false };
	while (true) {
		print_menu();
		int choice = 0;
		if (!(std::cin >> choice)) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "Invalid input, please try again.\n";
			continue;
		}
		switch (choice) {
		case 1: {
			int slot = read_slot();
			vectors[slot].clear();
			created[slot] = true;
			std::cout << "Vector " << slot + 1 << " = " << vectors[slot] << '\n';
			break;
		}
		case 2: {
			int slot = read_slot();
			if (!created[slot]) {
				std::cout << "Vector " << slot + 1 << " has not been created yet.\n";
				break;
			}
			int destination = 1 - slot;
			std::vector<int> copy(vectors[slot]);
			vectors[destination] = copy;
			created[destination] = true;
			std::cout << "Vector " << destination + 1 << " = " << vectors[destination] << '\n';
			break;
		}
		case 3: {
			int slot = read_slot();
			std::size_t size = read_size("Vector dimension: ");
			int lower = read_value("Lower bound");
			int upper = read_value("Upper bound");
			if (lower > upper) {
				std::cout << "The lower bound cannot be greater than the upper bound.\n";
				break;
			}
			unsigned int seed = read_seed("Enter the seed: ");
			std::mt19937 engine(seed);
			std::uniform_int_distribution<int> dist(lower, upper);
			vectors[slot].resize(size);
			for (int& value : vectors[slot]) {
				value = dist(engine);
			}
			created[slot] = true;
			std::cout << "Vector " << slot + 1 << " = " << vectors[slot] << '\n';
			break;
		}
		case 4: {
			int slot = read_slot();
			if (!created[1 - slot]) {
				std::cout << "Source vector has not been created yet.\n";
				break;
			}
			vectors[slot] = vectors[1 - slot];
			created[slot] = true;
			std::cout << "Vector " << slot + 1 << " = " << vectors[slot] << '\n';
			break;
		}
		case 5: {
			int slot = read_slot();
			std::size_t size = read_size("Vector dimension: ");
			std::vector<int> temp;
			temp.reserve(size);
			for (std::size_t i = 0; i < size; ++i) {
				temp.push_back(read_value("Element"));
			}
			vectors[slot] = temp;
			created[slot] = true;
			std::cout << "Vector " << slot + 1 << " = " << vectors[slot] << '\n';
			break;
		}
		case 6:
		case 7:
		case 8: {
			int slot = read_slot();
			if (!created[slot]) {
				std::cout << "Vector " << slot + 1 << " has not been created yet.\n";
				break;
			}
			stats result = run_sort(choice - 6, vectors[slot]);
			std::cout << "Vector " << slot + 1 << " = " << vectors[slot] << '\n';
			std::cout << "Comparisons: " << result.comparison_count << '\n';
			std::cout << "Copies: " << result.copy_count << '\n';
			break;
		}
		case 9: {
			int slot = read_slot();
			if (!created[slot]) {
				std::cout << "Vector " << slot + 1 << " has not been created yet.\n";
				break;
			}
			std::cout << "Vector " << slot + 1 << " = " << vectors[slot] << '\n';
			break;
		}
		case 10: {
			int slot = read_slot();
			if (!created[slot]) {
				std::cout << "Vector " << slot + 1 << " has not been created yet.\n";
				break;
			}
			for (int sort_type = 0; sort_type < 3; ++sort_type) {
				std::vector<int> temp = vectors[slot];
				stats result = run_sort(sort_type, temp);
				std::cout << sort_type + 1 << ". "
					<< (sort_type == 0 ? "Bubble Sort" : sort_type == 1 ? "Shaker Sort" : "Natural Two-Way Merge Sort") << '\n';
				std::cout << "Comparisons: " << result.comparison_count << '\n';
				std::cout << "Copies: " << result.copy_count << '\n';
				std::cout << "Sorted: " << temp << '\n';
			}
			break;
		}
		case 11:
			experiment();
			break;
		case 12:
			std::cout << "Goodbye\n";
			return;
		default:
			std::cout << "Unknown menu item, please try again.\n";
			break;
		}
	}
}

int main() {
	run_menu();
	return 0;
}