#include <iostream>
#include <pqxx/pqxx>
#include <string>

using namespace std;

void showMenu() {
    cout << "\n=== ТРЕКЕР СЕРИАЛОВ И ФИЛЬМОВ ===\n";
    cout << "=== ПРОСМОТР ===\n";
    cout << "1. Все сериалы и фильмы\n";
    cout << "2. Все пользователи\n";
    cout << "3. Все жанры\n";
    cout << "4. Все студии\n";

    cout << "\n=== ПОИСК ===\n";
    cout << "5. Контент по студии\n";
    cout << "6. Контент по жанру\n";
    cout << "7. Сериалы в процессе просмотра\n";

    cout << "\n=== ОПЕРАЦИИ ===\n";
    cout << "8. Начать просмотр сериала\n";
    cout << "9. Завершить просмотр\n";
    cout << "10. Добавить новый контент\n";
    cout << "11. Добавить пользователя\n";

    cout << "\n=== АНАЛИТИКА ===\n";
    cout << "12. Студии с >1 контентом (GROUP BY + HAVING)\n";
    cout << "13. Самый старый контент (подзапрос)\n";
    cout << "14. Все студии (LEFT JOIN)\n";
    cout << "15. Статистика\n";

    cout << "\n=== SQL-ИНЪЕКЦИИ (ДЕМО) ===\n";
    cout << "16. Уязвимый поиск\n";
    cout << "17. UNION-инъекция\n";
    cout << "18. Уязвимое удаление\n";

    cout << "\n0. Выход\n";
}

int main() {
    try {
        // Подключение к базе данных
        pqxx::connection conn("host=localhost port=5433 dbname=series_tracker user=postgres");

        if (!conn.is_open()) {
            cout << "Ошибка подключения к базе данных!" << endl;
            return 1;
        }

        cout << "Подключение к PostgreSQL успешно!" << endl;
        
        // Показываем меню только один раз при запуске
        showMenu();

        int choice;
        
        do {
            cout << "\nВыбор: ";
            cin >> choice;
            cin.ignore();

            pqxx::work txn(conn);

            switch(choice) {
                case 1: {
                    cout << "\n=== Все сериалы и фильмы ===\n";
                    pqxx::result res = txn.exec(
                        "SELECT c.content_id, c.title, s.name as studio, "
                        "g.name as genre, c.release_year, c.episodes, c.type "
                        "FROM content c "
                        "JOIN studios s ON c.studio_id = s.studio_id "
                        "JOIN genres g ON c.genre_id = g.genre_id "
                        "ORDER BY c.content_id"
                    );

                    for (const auto& row : res) {
                        cout << "ID:" << row["content_id"].as<int>()
                             << " «" << row["title"].c_str() << "»\n"
                             << "   Студия: " << row["studio"].c_str()
                             << ", Жанр: " << row["genre"].c_str()
                             << ", Год: " << row["release_year"].as<int>()
                             << ", Эпизодов: " << row["episodes"].as<int>()
                             << ", Тип: " << row["type"].c_str() << "\n";
                    }
                    cout << "Всего: " << res.size() << " контента\n";
                    break;
                }

                case 2: {
                    cout << "\n=== Все пользователи ===\n";
                    pqxx::result res = txn.exec(
                        "SELECT user_id, username, email, subscription_type "
                        "FROM users ORDER BY user_id"
                    );

                    for (const auto& row : res) {
                        cout << "ID:" << row["user_id"].as<int>()
                             << " " << row["username"].c_str() << "\n"
                             << "   Email: " << row["email"].c_str()
                             << ", Подписка: " << row["subscription_type"].c_str() << "\n";
                    }
                    cout << "Всего: " << res.size() << " пользователей\n";
                    break;
                }

                case 3: {
                    cout << "\n=== Все жанры ===\n";
                    pqxx::result res = txn.exec(
                        "SELECT g.genre_id, g.name, COUNT(c.content_id) as content_count "
                        "FROM genres g "
                        "LEFT JOIN content c ON g.genre_id = c.genre_id "
                        "GROUP BY g.genre_id, g.name "
                        "ORDER BY g.genre_id"
                    );

                    for (const auto& row : res) {
                        cout << "ID:" << row["genre_id"].as<int>()
                             << " " << row["name"].c_str()
                             << " (" << row["content_count"].as<int>() << " контента)\n";
                    }
                    break;
                }

                case 4: {
                    cout << "\n=== Все студии ===\n";
                    pqxx::result res = txn.exec(
                        "SELECT s.studio_id, s.name, s.country, "
                        "COUNT(c.content_id) as content_count "
                        "FROM studios s "
                        "LEFT JOIN content c ON s.studio_id = c.studio_id "
                        "GROUP BY s.studio_id, s.name, s.country "
                        "ORDER BY s.studio_id"
                    );

                    for (const auto& row : res) {
                        cout << "ID:" << row["studio_id"].as<int>()
                             << " " << row["name"].c_str()
                             << " (" << row["country"].c_str() << ")"
                             << " - " << row["content_count"].as<int>() << " контента\n";
                    }
                    break;
                }

                case 5: {
                    cout << "\nВведите название студии: ";
                    string studioName;
                    getline(cin, studioName);

                    pqxx::result res = txn.exec_params(
                        "SELECT c.content_id, c.title, c.release_year, c.type "
                        "FROM content c "
                        "JOIN studios s ON c.studio_id = s.studio_id "
                        "WHERE s.name ILIKE '%' || $1 || '%' "
                        "ORDER BY c.release_year",
                        studioName
                    );

                    cout << "\n=== Контент студии \"" << studioName << "\" ===\n";
                    if (res.size() == 0) {
                        cout << "Не найдено\n";
                    } else {
                        for (const auto& row : res) {
                            cout << "ID:" << row["content_id"].as<int>()
                                 << " «" << row["title"].c_str() << "»"
                                 << " (" << row["release_year"].as<int>()
                                 << ", " << row["type"].c_str() << ")\n";
                        }
                    }
                    break;
                }

                case 6: {
                    cout << "\nВведите жанр: ";
                    string genre;
                    getline(cin, genre);

                    pqxx::result res = txn.exec_params(
                        "SELECT c.content_id, c.title, s.name as studio, c.release_year "
                        "FROM content c "
                        "JOIN studios s ON c.studio_id = s.studio_id "
                        "JOIN genres g ON c.genre_id = g.genre_id "
                        "WHERE g.name = $1 "
                        "ORDER BY c.title",
                        genre
                    );

                    cout << "\n=== Контент жанра \"" << genre << "\" ===\n";
                    if (res.size() == 0) {
                        cout << "Не найдено\n";
                    } else {
                        for (const auto& row : res) {
                            cout << "ID:" << row["content_id"].as<int>()
                                 << " «" << row["title"].c_str() << "»"
                                 << " (" << row["studio"].c_str()
                                 << ", " << row["release_year"].as<int>() << ")\n";
                        }
                    }
                    break;
                }

                case 7: {
                    cout << "\n=== Сериалы в процессе просмотра ===\n";
                    pqxx::result res = txn.exec(
                        "SELECT w.watch_id, c.content_id, c.title, "
                        "u.user_id, u.username as user, w.start_date, w.current_episode "
                        "FROM watching w "
                        "JOIN content c ON w.content_id = c.content_id "
                        "JOIN users u ON w.user_id = u.user_id "
                        "WHERE w.completed = false "
                        "ORDER BY w.start_date"
                    );

                    if (res.size() == 0) {
                        cout << "Нет активных просмотров\n";
                    } else {
                        for (const auto& row : res) {
                            cout << "Просмотр ID:" << row["watch_id"].as<int>() << "\n"
                                 << "   Контент ID:" << row["content_id"].as<int>()
                                 << " «" << row["title"].c_str() << "»\n"
                                 << "   Пользователь ID:" << row["user_id"].as<int>()
                                 << " " << row["user"].c_str() << "\n"
                                 << "   Начало: " << row["start_date"].as<string>()
                                 << ", Эпизод: " << row["current_episode"].as<int>() << "\n";
                        }
                    }
                    cout << "Всего в процессе: " << res.size() << "\n";
                    break;
                }

                case 8: {
                    cout << "\n=== Начать просмотр сериала ===\n";
                    int contentId, userId;

                    cout << "ID контента: ";
                    cin >> contentId;
                    cout << "ID пользователя: ";
                    cin >> userId;
                    cin.ignore();

                    // Проверка существования
                    pqxx::result contentCheck = txn.exec_params(
                        "SELECT COUNT(*) FROM content WHERE content_id = $1", contentId);
                    pqxx::result userCheck = txn.exec_params(
                        "SELECT COUNT(*) FROM users WHERE user_id = $1", userId);

                    if (contentCheck[0][0].as<int>() == 0) {
                        cout << "Контент не найден!\n";
                        break;
                    }
                    if (userCheck[0][0].as<int>() == 0) {
                        cout << "Пользователь не найден!\n";
                        break;
                    }

                    // Проверка, не смотрит ли уже
                    pqxx::result watchingCheck = txn.exec_params(
                        "SELECT COUNT(*) FROM watching "
                        "WHERE content_id = $1 AND user_id = $2 AND completed = false",
                        contentId, userId);

                    if (watchingCheck[0][0].as<int>() > 0) {
                        cout << "Уже смотрите этот контент!\n";
                        break;
                    }

                    // Начало просмотра
                    txn.exec_params(
                        "INSERT INTO watching (content_id, user_id, completed, current_episode) "
                        "VALUES ($1, $2, false, 1)",
                        contentId, userId);

                    cout << "Начали просмотр!\n";
                    break;
                }

                case 9: {
                    cout << "\n=== Завершить просмотр ===\n";
                    int watchId;
                    cout << "ID просмотра: ";
                    cin >> watchId;
                    cin.ignore();

                    txn.exec_params(
                        "UPDATE watching SET completed = true, end_date = CURRENT_DATE "
                        "WHERE watch_id = $1 AND completed = false",
                        watchId);

                    cout << "Просмотр завершен!\n";
                    break;
                }

                case 10: {
                    cout << "\n=== Добавить новый контент ===\n";
                    string title, studioName, genreName, type;
                    int year, episodes;

                    cout << "Название: ";
                    getline(cin, title);
                    cout << "Студия: ";
                    getline(cin, studioName);
                    cout << "Жанр: ";
                    getline(cin, genreName);
                    cout << "Тип (сериал/фильм/мультфильм): ";
                    getline(cin, type);
                    cout << "Год выхода: ";
                    cin >> year;
                    cout << "Количество эпизодов (для фильма 1): ";
                    cin >> episodes;
                    cin.ignore();

                    // Студия
                    pqxx::result studioRes = txn.exec_params(
                        "SELECT studio_id FROM studios WHERE name = $1", studioName);
                    int studioId;
                    if (studioRes.size() == 0) {
                        txn.exec_params("INSERT INTO studios (name, country) VALUES ($1, 'Неизвестно')", studioName);
                        studioRes = txn.exec_params("SELECT studio_id FROM studios WHERE name = $1", studioName);
                        studioId = studioRes[0][0].as<int>();
                    } else {
                        studioId = studioRes[0][0].as<int>();
                    }

                    // Жанр
                    pqxx::result genreRes = txn.exec_params(
                        "SELECT genre_id FROM genres WHERE name = $1", genreName);
                    int genreId;
                    if (genreRes.size() == 0) {
                        txn.exec_params("INSERT INTO genres (name) VALUES ($1)", genreName);
                        genreRes = txn.exec_params("SELECT genre_id FROM genres WHERE name = $1", genreName);
                        genreId = genreRes[0][0].as<int>();
                    } else {
                        genreId = genreRes[0][0].as<int>();
                    }

                    // Контент
                    pqxx::result contentRes = txn.exec_params(
                        "INSERT INTO content (title, studio_id, genre_id, release_year, episodes, type) "
                        "VALUES ($1, $2, $3, $4, $5, $6) RETURNING content_id",
                        title, studioId, genreId, year, episodes, type);

                    int contentId = contentRes[0][0].as<int>();
                    cout << "Контент добавлен! ID: " << contentId << "\n";
                    break;
                }

                case 11: {
                    cout << "\n=== Добавление пользователя ===\n";
                    string username, email, subscription;

                    cout << "Имя пользователя: ";
                    getline(cin, username);
                    cout << "Email: ";
                    getline(cin, email);
                    cout << "Тип подписки (free/premium): ";
                    getline(cin, subscription);

                    pqxx::result userRes = txn.exec_params(
                        "INSERT INTO users (username, email, subscription_type) "
                        "VALUES ($1, $2, $3) RETURNING user_id",
                        username, email, subscription);

                    int userId = userRes[0][0].as<int>();
                    cout << "Пользователь добавлен! ID: " << userId << "\n";
                    break;
                }

                case 12: {
                    cout << "\n=== Студии с несколькими контентами ===\n";
                    pqxx::result res = txn.exec(
                        "SELECT s.name, s.country, COUNT(c.content_id) as content_count "
                        "FROM studios s "
                        "JOIN content c ON s.studio_id = c.studio_id "
                        "GROUP BY s.name, s.country "
                        "HAVING COUNT(c.content_id) > 1 "
                        "ORDER BY content_count DESC"
                    );

                    if (res.size() == 0) {
                        cout << "Нет таких студий\n";
                    } else {
                        for (const auto& row : res) {
                            cout << row["name"].c_str()
                                 << " (" << row["country"].c_str() << ")"
                                 << " - " << row["content_count"].as<int>() << " контента\n";
                        }
                    }
                    break;
                }

                case 13: {
                    cout << "\n=== Самый старый контент студий ===\n";
                    pqxx::result res = txn.exec(
                        "SELECT s.name, c.title, c.release_year "
                        "FROM content c "
                        "JOIN studios s ON c.studio_id = s.studio_id "
                        "WHERE c.release_year = ("
                        "    SELECT MIN(release_year) "
                        "    FROM content c2 "
                        "    WHERE c2.studio_id = c.studio_id"
                        ") "
                        "ORDER BY c.release_year"
                    );

                    for (const auto& row : res) {
                        cout << row["name"].c_str()
                             << ": «" << row["title"].c_str() << "»"
                             << " (" << row["release_year"].as<int>() << ")\n";
                    }
                    break;
                }

                case 14: {
                    cout << "\n=== Все студии (даже без контента) ===\n";
                    pqxx::result res = txn.exec(
                        "SELECT s.name, s.country, "
                        "COUNT(c.content_id) as content_count "
                        "FROM studios s "
                        "LEFT JOIN content c ON s.studio_id = c.studio_id "
                        "GROUP BY s.name, s.country "
                        "ORDER BY content_count DESC"
                    );

                    for (const auto& row : res) {
                        cout << row["name"].c_str()
                             << " (" << row["country"].c_str() << ")"
                             << " - " << row["content_count"].as<int>() << " контента\n";
                    }
                    break;
                }

                case 15: {
                    cout << "\n=== Статистика ===\n";
                    pqxx::result stats = txn.exec(
                        "SELECT "
                        "(SELECT COUNT(*) FROM content) as content, "
                        "(SELECT COUNT(*) FROM studios) as studios, "
                        "(SELECT COUNT(*) FROM users) as users, "
                        "(SELECT COUNT(*) FROM genres) as genres, "
                        "(SELECT COUNT(*) FROM watching WHERE completed = false) as watching, "
                        "(SELECT AVG(episodes)::numeric(10,1) FROM content) as avg_episodes"
                    );

                    auto row = stats[0];
                    cout << "Контент: " << row["content"].as<int>() << "\n";
                    cout << "Студии: " << row["studios"].as<int>() << "\n";
                    cout << "Пользователи: " << row["users"].as<int>() << "\n";
                    cout << "Жанры: " << row["genres"].as<int>() << "\n";
                    cout << "В процессе просмотра: " << row["watching"].as<int>() << "\n";
                    cout << "Среднее кол-во эпизодов: " << row["avg_episodes"].as<string>() << "\n";
                    break;
                }

                case 16: {
                    cout << "\n=== Демонстрация SQL-инъекции: Уязвимый поиск ===\n";
                    cout << "Введите название контента: ";
                    string searchTitle;
                    getline(cin, searchTitle);

                    string vulnerableSQL =
                        "SELECT c.title, s.name as studio, c.release_year "
                        "FROM content c "
                        "JOIN studios s ON c.studio_id = s.studio_id "
                        "WHERE c.title LIKE '%" + searchTitle + "%'";

                    cout << "Запрос: " << vulnerableSQL << "\n\n";

                    try {
                        pqxx::result res = txn.exec(vulnerableSQL);

                        if (res.size() == 0) {
                            cout << "Не найдено\n";
                        } else {
                            for (const auto& row : res) {
                                cout << "• " << row["title"].c_str()
                                     << " (" << row["studio"].c_str()
                                     << ", " << row["release_year"].as<int>() << ")\n";
                            }
                        }

                        cout << "\nПример инъекции: ' OR '1'='1\n";
                        cout << "Покажет весь контент!\n";

                    } catch (const exception& e) {
                        cout << "Ошибка: " << e.what() << endl;
                    }
                    break;
                }

                case 17: {
                    cout << "\n=== Демонстрация SQL-инъекции: UNION-based ===\n";
                    cout << "ID жанров:\n";

                    pqxx::result genres = txn.exec("SELECT genre_id, name FROM genres ORDER BY genre_id");
                    for (const auto& row : genres) {
                        cout << "ID " << row["genre_id"].as<int>()
                             << " - " << row["name"].c_str() << "\n";
                    }

                    cout << "\nВведите ID жанра: ";
                    string genreId;
                    getline(cin, genreId);

                    string unionSQL =
                        "SELECT title, release_year FROM content "
                        "WHERE genre_id = " + genreId;

                    cout << "Запрос: " << unionSQL << "\n\n";
                    cout << "Пример инъекции: 1 UNION SELECT email, subscription_type FROM users --\n";
                    cout << "Покажет email и типы подписки пользователей!\n\n";

                    try {
                        pqxx::result res = txn.exec(unionSQL);

                        if (res.size() == 0) {
                            cout << "Не найдено\n";
                        } else {
                            for (const auto& row : res) {
                                cout << "| " << row[0].c_str() << " | " << row[1].c_str() << " |\n";
                            }
                        }
                    } catch (const exception& e) {
                        cout << "Ошибка: " << e.what() << endl;
                    }
                    break;
                }

                case 18: {
                    cout << "\n=== Демонстрация SQL-инъекции: Уязвимое удаление ===\n";
                    cout << "Введите ID контента для удаления из просмотра: ";
                    string contentId;
                    getline(cin, contentId);

                    string dangerousSQL =
                        "DELETE FROM watching WHERE content_id = " + contentId;

                    cout << "Запрос: " << dangerousSQL << "\n";
                    cout << "Пример инъекции: 1 OR 1=1\n";
                    cout << "Удалит все записи о просмотре!\n";
                    cout << "\n[ДЕМО] В реальной системе запрос был бы выполнен.\n";
                    cout << "Защита: используйте параметризованные запросы!\n";
                    break;
                }

                case 0:
                    cout << "\nВыход...\n";
                    break;

                default:
                    cout << "Неверный выбор! Попробуйте снова.\n";
            }

            if (choice != 0) {
                txn.commit();
            }

        } while (choice != 0);

    } catch (const exception &e) {
        cerr << "Ошибка: " << e.what() << endl;
        return 1;
    }

    return 0;
}