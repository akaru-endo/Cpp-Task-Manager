#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>

// タスクの情報を保持する構造体
struct Task {
    int id;
    std::string title;
    bool is_completed;
};

// タスク管理クラス
class TaskManager {
private:
    std::vector<Task> tasks;
    int next_id = 1;
    const std::string filename = "tasks.txt";

public:
    TaskManager() {
        load_tasks();
    }

    // タスクの追加
    void add_task(const std::string& title) {
        if (title.empty()) {
            std::cout << "[エラー] タスク名が空です。\n";
            return;
        }
        Task new_task = { next_id++, title, false };
        tasks.push_back(new_task);
        std::cout << "-> タスク「" << title << "」を追加しました。(ID: " << new_task.id << ")\n";
    }

    // タスク一覧の表示
    void list_tasks() const {
        if (tasks.empty()) {
            std::cout << "\n現在登録されているタスクはありません。\n";
            return;
        }

        std::cout << "\n=================== タスク一覧 ===================\n";
        std::cout << std::left << std::setw(6) << "ID" 
                  << std::setw(10) << "状態" 
                  << "タスク名\n";
        std::cout << "--------------------------------------------------\n";

        for (const auto& task : tasks) {
            std::string status = task.is_completed ? "[完了]" : "[未完了]";
            std::cout << std::left << std::setw(6) << task.id 
                      << std::setw(10) << status 
                      << task.title << "\n";
        }
        std::cout << "==================================================\n";
    }

    // タスクを完了状態にする
    void complete_task(int id) {
        for (auto& task : tasks) {
            if (task.id == id) {
                if (task.is_completed) {
                    std::cout << "-> ID " << id << " はすでに完了しています。\n";
                } else {
                    task.is_completed = true;
                }
                return;
            }
        }
        std::cout << "[エラー] 指定されたID " << id << " のタスクが見つかりません。\n";
    }

    // タスクの削除
    void delete_task(int id) {
        for (auto it = tasks.begin(); it != tasks.end(); ++it) {
            if (it->id == id) {
                std::cout << "-> タスク「" << it->title << "」を削除しました。\n";
                tasks.erase(it);
                return;
            }
        }
        std::cout << "[エラー] 指定されたID " << id << " のタスクが見つかりません。\n";
    }

    // ファイルへ保存（CSV形式）
    void save_tasks() const {
        std::ofstream file(filename);
        if (!file.is_open()) {
            std::cout << "[エラー] ファイルへの保存に失敗しました。\n";
            return;
        }

        for (const auto& task : tasks) {
            file << task.id << "," << task.is_completed << "," << task.title << "\n";
        }
        std::cout << "-> データを " << filename << " に保存しました。\n";
    }

    // ファイルから読み込み
    void load_tasks() {
        std::ifstream file(filename);
        if (!file.is_open()) return; // 初回起動時などファイルがなければスルー

        tasks.clear();
        std::string line;
        int max_id = 0;

        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string id_str, status_str, title;

            if (std::getline(ss, id_str, ',') &&
                std::getline(ss, status_str, ',') &&
                std::getline(ss, title)) {
                
                int id = std::stoi(id_str);
                bool is_completed = (status_str == "1");
                tasks.push_back({ id, title, is_completed });

                if (id > max_id) max_id = id;
            }
        }
        next_id = max_id + 1;
    }
};

// メイン関数（メニュー制御）
int main() {
    TaskManager manager;
    int choice = 0;

    while (true) {
        std::cout << "\n--- C++ Task Manager ---\n";
        std::cout << "1. タスクを表示\n";
        std::cout << "2. タスクを追加\n";
        std::cout << "3. タスクを完了にする\n";
        std::cout << "4. タスクを削除\n";
        std::cout << "5. 保存して終了\n";
        std::cout << "選択してください (1-5): ";
        
        std::cin >> choice;

        // 数値以外の不正入力対策
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(1024, '\n');
            std::cout << "[エラー] 有効な数字を入力してください。\n";
            continue;
        }

        if (choice == 1) {
            manager.list_tasks();
        } 
        else if (choice == 2) {
            std::cin.ignore(); // 改行文字の読み飛ばし
            std::string title;
            std::cout << "追加するタスク名を入力: ";
            std::getline(std::cin, title);
            manager.add_task(title);
        } 
        else if (choice == 3) {
            int id;
            std::cout << "完了にするタスクのIDを入力: ";
            std::cin >> id;
            manager.complete_task(id);
        } 
        else if (choice == 4) {
            int id;
            std::cout << "削除するタスクのIDを入力: ";
            std::cin >> id;
            manager.delete_task(id);
        } 
        else if (choice == 5) {
            manager.save_tasks();
            std::cout << "アプリケーションを終了します。お疲れ様でした！\n";
            break;
        } 
        else {
            std::cout << "[エラー] 1〜5の番号を入力してください。\n";
        }
    }

    return 0;
}