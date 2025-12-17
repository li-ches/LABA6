-- Добавляем студии
INSERT INTO studios (name, country) VALUES
('HBO', 'США'),
('Netflix', 'США'),
('Disney', 'США'),
('Studio Ghibli', 'Япония'),
('Марвел', 'США'),
('DC', 'США'),
('Pixar', 'США');

-- Добавляем жанры
INSERT INTO genres (name) VALUES
('Фантастика'),
('Фэнтези'),
('Драма'),
('Комедия'),
('Боевик'),
('Аниме'),
('Мультфильм'),
('Детектив');

-- Добавляем контент
INSERT INTO content (title, studio_id, genre_id, release_year, episodes, type) VALUES
('Игра престолов', 1, 2, 2011, 73, 'сериал'),
('Черное зеркало', 2, 1, 2011, 22, 'сериал'),
('Мандалорец', 3, 1, 2019, 16, 'сериал'),
('Унесенные призраками', 4, 6, 2001, 1, 'аниме'),
('Мстители: Финал', 5, 5, 2019, 1, 'фильм'),
('Бэтмен', 6, 5, 2022, 1, 'фильм'),
('История игрушек', 7, 7, 1995, 1, 'мультфильм'),
('Очень странные дела', 2, 1, 2016, 34, 'сериал');

-- Добавляем пользователей
INSERT INTO users (username, email, subscription_type) VALUES
('киноман', 'cinema@mail.ru', 'premium'),
('сериал lover', 'series@gmail.com', 'free'),
('анимешник', 'anime@yandex.ru', 'premium'),
('мультики', 'cartoons@mail.ru', 'free');

-- Добавляем записи о просмотре
INSERT INTO watching (content_id, user_id, start_date, end_date, current_episode, completed) VALUES
(1, 1, '2024-01-15', '2024-03-15', 73, true),
(4, 3, '2024-03-01', NULL, 1, false),
(2, 2, '2024-02-10', '2024-03-10', 22, true),
(5, 4, '2024-04-01', NULL, 1, false),
(8, 1, '2024-05-01', NULL, 20, false);