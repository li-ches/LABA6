DROP TABLE IF EXISTS watching;
DROP TABLE IF EXISTS content;
DROP TABLE IF EXISTS users;
DROP TABLE IF EXISTS genres;
DROP TABLE IF EXISTS studios;

-- Таблица студий
CREATE TABLE studios (
    studio_id SERIAL PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    country VARCHAR(50)
);

-- Таблица жанров
CREATE TABLE genres (
    genre_id SERIAL PRIMARY KEY,
    name VARCHAR(50) NOT NULL UNIQUE
);

-- Таблица контента (сериалы, фильмы, мультфильмы)
CREATE TABLE content (
    content_id SERIAL PRIMARY KEY,
    title VARCHAR(200) NOT NULL,
    studio_id INTEGER REFERENCES studios(studio_id) ON DELETE CASCADE,
    genre_id INTEGER REFERENCES genres(genre_id) ON DELETE SET NULL,
    release_year INTEGER,
    episodes INTEGER,
    type VARCHAR(20) CHECK (type IN ('сериал', 'фильм', 'мультфильм', 'аниме'))
);

-- Таблица пользователей
CREATE TABLE users (
    user_id SERIAL PRIMARY KEY,
    username VARCHAR(50) NOT NULL UNIQUE,
    email VARCHAR(100) UNIQUE,
    subscription_type VARCHAR(20) DEFAULT 'free',
    registration_date DATE DEFAULT CURRENT_DATE
);

-- Таблица просмотров
CREATE TABLE watching (
    watch_id SERIAL PRIMARY KEY,
    content_id INTEGER REFERENCES content(content_id) ON DELETE CASCADE,
    user_id INTEGER REFERENCES users(user_id) ON DELETE CASCADE,
    start_date DATE DEFAULT CURRENT_DATE,
    end_date DATE,
    current_episode INTEGER DEFAULT 1,
    completed BOOLEAN DEFAULT FALSE
);