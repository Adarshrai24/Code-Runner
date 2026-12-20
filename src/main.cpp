#include<iostream>
#include<filesystem>

int main(int argc, char const *argv[]) {
    if (argc != 3) {
        std::cout << "Status: Failed" << std::endl; // status
        std::cout << "Exit code: " << 1 << std::endl;
        std::cerr << "Error: invalid number of arguments given: " << argc << std::endl;
        return 1;
    }
    const std::string file_path = argv[2];

    // Handle if the file even exits or not
    if (!std::filesystem::exists(file_path)) {
        std::cout << "Status: Failed" << std::endl; // status
        std::cout << "Exit code: " << 1 << std::endl;
        std::cerr << "Error: No such file exists: " << file_path << std::endl;
        return 1;
    }

    const std::string compile_path = "g++ " + file_path + " -o child";

    // system() just execute a shell command
    // it takes const char* argument only
    int exe = system(compile_path.c_str());

    if (exe != 0) {
        std::cout << "Status: Failed" << std::endl; // status
        std::cout << "Exit code: " << exe << std::endl;
        std::cerr << "Error: Compilation Failed" << std::endl;
        return 1;
    }

    exe = system("./child");
    if (exe != 0) {
        std::cout << "Status: Failed" << std::endl; // status
        std::cout << "Exit code: " << exe << std::endl;
        std::cerr << "Error: Run Time Error" << std::endl;
        return 1;
    }
    std::cout << "Status: Success" << std::endl;
    std::cout << "Exit code: " << exe << std::endl; 
}
