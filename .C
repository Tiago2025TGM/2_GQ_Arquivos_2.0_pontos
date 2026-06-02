#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VIDEO_FILE "videos.dat"
#define USER_FILE "users.dat"
#define TEMP_FILE "temp.dat"
#define MAX_TITLE 100
#define MAX_GENRE 50
#define MAX_NAME 100
#define MAX_FAVORITES 10

typedef struct {
    int id;
    char title[MAX_TITLE];
    char genre[MAX_GENRE];
    int duration; // em minutos
    float rating;
} Video;

typedef struct {
    int id;
    char name[MAX_NAME];
    int age;
    int favorites_count;
    int favorite_ids[MAX_FAVORITES];
} User;

void read_line(char *buffer, size_t size) {
    if (fgets(buffer, size, stdin)) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    }
}

int get_next_id(const char *filename, size_t record_size) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        return 1;
    }

    int max_id = 0;
    while (1) {
        int id;
        if (fread(&id, sizeof(int), 1, file) != 1) break;
        if (fseek(file, record_size - sizeof(int), SEEK_CUR) != 0) break;
        if (id > max_id) max_id = id;
    }
    fclose(file);
    return max_id + 1;
}

int find_video_index(int id, Video *result) {
    FILE *file = fopen(VIDEO_FILE, "rb");
    if (!file) return -1;
    Video video;
    int index = 0;
    while (fread(&video, sizeof(Video), 1, file) == 1) {
        if (video.id == id) {
            if (result) *result = video;
            fclose(file);
            return index;
        }
        index++;
    }
    fclose(file);
    return -1;
}

int find_user_index(int id, User *result) {
    FILE *file = fopen(USER_FILE, "rb");
    if (!file) return -1;
    User user;
    int index = 0;
    while (fread(&user, sizeof(User), 1, file) == 1) {
        if (user.id == id) {
            if (result) *result = user;
            fclose(file);
            return index;
        }
        index++;
    }
    fclose(file);
    return -1;
}

void print_video(const Video *video) {
    printf("ID: %d\n", video->id);
    printf("Título: %s\n", video->title);
    printf("Gênero: %s\n", video->genre);
    printf("Duração: %d minutos\n", video->duration);
    printf("Avaliação: %.1f\n", video->rating);
    printf("--------------------------\n");
}

void print_user(const User *user) {
    printf("ID: %d\n", user->id);
    printf("Nome: %s\n", user->name);
    printf("Idade: %d\n", user->age);
    printf("Favoritos (%d): ", user->favorites_count);
    for (int i = 0; i < user->favorites_count; i++) {
        printf("%d%s", user->favorite_ids[i], i + 1 < user->favorites_count ? ", " : "\n");
    }
    if (user->favorites_count == 0) printf("Nenhum favorito\n");
    printf("--------------------------\n");
}

void list_all_videos(void) {
    FILE *file = fopen(VIDEO_FILE, "rb");
    if (!file) {
        printf("Nenhum vídeo cadastrado ainda.\n");
        return;
    }
    Video video;
    printf("=== Lista de Vídeos ===\n");
    while (fread(&video, sizeof(Video), 1, file) == 1) {
        print_video(&video);
    }
    fclose(file);
}

void list_all_users(void) {
    FILE *file = fopen(USER_FILE, "rb");
    if (!file) {
        printf("Nenhum usuário cadastrado ainda.\n");
        return;
    }
    User user;
    printf("=== Lista de Usuários ===\n");
    while (fread(&user, sizeof(User), 1, file) == 1) {
        print_user(&user);
    }
    fclose(file);
}

void add_video(void) {
    Video video;
    video.id = get_next_id(VIDEO_FILE, sizeof(Video));

    printf("Cadastro de novo vídeo\n");
    printf("Título: ");
    read_line(video.title, MAX_TITLE);
    printf("Gênero: ");
    read_line(video.genre, MAX_GENRE);
    printf("Duração (minutos): ");
    scanf("%d", &video.duration);
    printf("Avaliação (0.0 a 10.0): ");
    scanf("%f", &video.rating);
    getchar();

    FILE *file = fopen(VIDEO_FILE, "ab");
    if (!file) {
        printf("Erro ao abrir arquivo de vídeos para escrita.\n");
        return;
    }
    fwrite(&video, sizeof(Video), 1, file);
    fclose(file);
    printf("Vídeo cadastrado com ID %d.\n", video.id);
}

void add_user(void) {
    User user;
    user.id = get_next_id(USER_FILE, sizeof(User));
    user.favorites_count = 0;

    printf("Cadastro de novo usuário\n");
    printf("Nome: ");
    read_line(user.name, MAX_NAME);
    printf("Idade: ");
    scanf("%d", &user.age);
    getchar();

    printf("Deseja adicionar vídeos favoritados agora? (S/N): ");
    char option;
    scanf(" %c", &option);
    getchar();
    if (option == 'S' || option == 's') {
        while (user.favorites_count < MAX_FAVORITES) {
            int vid;
            printf("ID do vídeo favorito (0 para terminar): ");
            scanf("%d", &vid);
            getchar();
            if (vid == 0) break;
            if (find_video_index(vid, NULL) < 0) {
                printf("Vídeo com ID %d não encontrado.\n", vid);
            } else {
                user.favorite_ids[user.favorites_count++] = vid;
                printf("Adicionado.\n");
            }
        }
    }

    FILE *file = fopen(USER_FILE, "ab");
    if (!file) {
        printf("Erro ao abrir arquivo de usuários para escrita.\n");
        return;
    }
    fwrite(&user, sizeof(User), 1, file);
    fclose(file);
    printf("Usuário cadastrado com ID %d.\n", user.id);
}

void show_video(void) {
    printf("Digite o ID do vídeo: ");
    int id;
    scanf("%d", &id);
    getchar();
    Video video;
    if (find_video_index(id, &video) < 0) {
        printf("Vídeo não encontrado.\n");
        return;
    }
    print_video(&video);
}

void show_user(void) {
    printf("Digite o ID do usuário: ");
    int id;
    scanf("%d", &id);
    getchar();
    User user;
    if (find_user_index(id, &user) < 0) {
        printf("Usuário não encontrado.\n");
        return;
    }
    print_user(&user);
}

void update_video(void) {
    printf("Digite o ID do vídeo para atualizar: ");
    int id;
    scanf("%d", &id);
    getchar();

    Video video;
    int index = find_video_index(id, &video);
    if (index < 0) {
        printf("Vídeo não encontrado.\n");
        return;
    }

    printf("Atualização de vídeo (deixe em branco para não alterar)\n");
    printf("Título atual: %s\nNovo título: ", video.title);
    char buffer[MAX_TITLE];
    read_line(buffer, MAX_TITLE);
    if (strlen(buffer) > 0) strcpy(video.title, buffer);

    printf("Gênero atual: %s\nNovo gênero: ", video.genre);
    read_line(buffer, MAX_GENRE);
    if (strlen(buffer) > 0) strcpy(video.genre, buffer);

    printf("Duração atual: %d\nNova duração (0 para manter): ", video.duration);
    int duration;
    scanf("%d", &duration);
    if (duration > 0) video.duration = duration;
    printf("Avaliação atual: %.1f\nNova avaliação (0 para manter): ", video.rating);
    float rating;
    scanf("%f", &rating);
    getchar();
    if (rating > 0.0f) video.rating = rating;

    FILE *file = fopen(VIDEO_FILE, "rb+");
    if (!file) {
        printf("Erro ao abrir arquivo de vídeos.\n");
        return;
    }
    fseek(file, index * sizeof(Video), SEEK_SET);
    fwrite(&video, sizeof(Video), 1, file);
    fclose(file);
    printf("Vídeo atualizado com sucesso.\n");
}

void update_user(void) {
    printf("Digite o ID do usuário para atualizar: ");
    int id;
    scanf("%d", &id);
    getchar();

    User user;
    int index = find_user_index(id, &user);
    if (index < 0) {
        printf("Usuário não encontrado.\n");
        return;
    }

    printf("Atualização de usuário (deixe em branco para não alterar)\n");
    printf("Nome atual: %s\nNovo nome: ", user.name);
    char buffer[MAX_NAME];
    read_line(buffer, MAX_NAME);
    if (strlen(buffer) > 0) strcpy(user.name, buffer);

    printf("Idade atual: %d\nNova idade (0 para manter): ", user.age);
    int age;
    scanf("%d", &age);
    if (age > 0) user.age = age;

    getchar();
    printf("Favoritos atuais (%d):\n", user.favorites_count);
    for (int i = 0; i < user.favorites_count; i++) {
        printf("%d: %d\n", i + 1, user.favorite_ids[i]);
    }
    printf("Deseja atualizar a lista de favoritos? (S/N): ");
    char option;
    scanf(" %c", &option);
    getchar();
    if (option == 'S' || option == 's') {
        user.favorites_count = 0;
        while (user.favorites_count < MAX_FAVORITES) {
            int vid;
            printf("ID do vídeo favorito (0 para terminar): ");
            scanf("%d", &vid);
            getchar();
            if (vid == 0) break;
            if (find_video_index(vid, NULL) < 0) {
                printf("Vídeo com ID %d não encontrado.\n", vid);
            } else {
                user.favorite_ids[user.favorites_count++] = vid;
                printf("Adicionado.\n");
            }
        }
    }

    FILE *file = fopen(USER_FILE, "rb+");
    if (!file) {
        printf("Erro ao abrir arquivo de usuários.\n");
        return;
    }
    fseek(file, index * sizeof(User), SEEK_SET);
    fwrite(&user, sizeof(User), 1, file);
    fclose(file);
    printf("Usuário atualizado com sucesso.\n");
}

void remove_video(void) {
    printf("Digite o ID do vídeo a remover: ");
    int id;
    scanf("%d", &id);
    getchar();

    FILE *input = fopen(VIDEO_FILE, "rb");
    if (!input) {
        printf("Arquivo de vídeos não encontrado.\n");
        return;
    }
    FILE *output = fopen(TEMP_FILE, "wb");
    if (!output) {
        fclose(input);
        printf("Erro ao criar arquivo temporário.\n");
        return;
    }

    Video video;
    int found = 0;
    while (fread(&video, sizeof(Video), 1, input) == 1) {
        if (video.id == id) {
            found = 1;
            continue;
        }
        fwrite(&video, sizeof(Video), 1, output);
    }
    fclose(input);
    fclose(output);

    if (!found) {
        remove(TEMP_FILE);
        printf("Vídeo com ID %d não encontrado.\n", id);
        return;
    }

    remove(VIDEO_FILE);
    rename(TEMP_FILE, VIDEO_FILE);
    printf("Vídeo removido com sucesso.\n");
}

void remove_user(void) {
    printf("Digite o ID do usuário a remover: ");
    int id;
    scanf("%d", &id);
    getchar();

    FILE *input = fopen(USER_FILE, "rb");
    if (!input) {
        printf("Arquivo de usuários não encontrado.\n");
        return;
    }
    FILE *output = fopen(TEMP_FILE, "wb");
    if (!output) {
        fclose(input);
        printf("Erro ao criar arquivo temporário.\n");
        return;
    }

    User user;
    int found = 0;
    while (fread(&user, sizeof(User), 1, input) == 1) {
        if (user.id == id) {
            found = 1;
            continue;
        }
        fwrite(&user, sizeof(User), 1, output);
    }
    fclose(input);
    fclose(output);

    if (!found) {
        remove(TEMP_FILE);
        printf("Usuário com ID %d não encontrado.\n", id);
        return;
    }

    remove(USER_FILE);
    rename(TEMP_FILE, USER_FILE);
    printf("Usuário removido com sucesso.\n");
}

const char *get_video_title(int id) {
    static Video video;
    if (find_video_index(id, &video) < 0) return NULL;
    return video.title;
}

void report_users_favorites(void) {
    FILE *file = fopen(USER_FILE, "rb");
    if (!file) {
        printf("Nenhum usuário cadastrado ainda.\n");
        return;
    }
    User user;
    printf("=== Relatório de Usuários e Vídeos Favoritos ===\n");
    while (fread(&user, sizeof(User), 1, file) == 1) {
        printf("Usuário: %s (ID %d)\n", user.name, user.id);
        if (user.favorites_count == 0) {
            printf("  Nenhum favorito cadastrado.\n");
        } else {
            for (int i = 0; i < user.favorites_count; i++) {
                const char *title = get_video_title(user.favorite_ids[i]);
                if (title) {
                    printf("  - %s (ID %d)\n", title, user.favorite_ids[i]);
                } else {
                    printf("  - Vídeo não encontrado (ID %d)\n", user.favorite_ids[i]);
                }
            }
        }
        printf("--------------------------\n");
    }
    fclose(file);
}

void report_videos_popularity(void) {
    FILE *file = fopen(VIDEO_FILE, "rb");
    if (!file) {
        printf("Nenhum vídeo cadastrado ainda.\n");
        return;
    }

    Video *videos = NULL;
    size_t count = 0;
    Video video;
    while (fread(&video, sizeof(Video), 1, file) == 1) {
        videos = (Video *)realloc(videos, sizeof(Video) * (count + 1));
        videos[count++] = video;
    }
    fclose(file);

    if (count == 0) {
        printf("Nenhum vídeo cadastrado ainda.\n");
        free(videos);
        return;
    }

    int *favorites_count = (int *)calloc(count, sizeof(int));
    FILE *user_file = fopen(USER_FILE, "rb");
    if (user_file) {
        User user;
        while (fread(&user, sizeof(User), 1, user_file) == 1) {
            for (int i = 0; i < user.favorites_count; i++) {
                int vid = user.favorite_ids[i];
                for (size_t j = 0; j < count; j++) {
                    if (videos[j].id == vid) {
                        favorites_count[j]++;
                        break;
                    }
                }
            }
        }
        fclose(user_file);
    }

    printf("=== Relatório de Popularidade dos Vídeos ===\n");
    for (size_t i = 0; i < count; i++) {
        printf("%s (ID %d) - Favoritado por %d usuário(es)\n", videos[i].title, videos[i].id, favorites_count[i]);
    }
    free(videos);
    free(favorites_count);
}

void clear_screen(void) {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

int main(void) {
    int option;
    do {
        printf("=== Controle de Streaming de Vídeos ===\n");
        printf("1. Cadastrar vídeo\n");
        printf("2. Cadastrar usuário\n");
        printf("3. Atualizar vídeo\n");
        printf("4. Atualizar usuário\n");
        printf("5. Visualizar vídeo por ID\n");
        printf("6. Visualizar usuário por ID\n");
        printf("7. Listar todos os vídeos\n");
        printf("8. Listar todos os usuários\n");
        printf("9. Remover vídeo\n");
        printf("10. Remover usuário\n");
        printf("11. Relatório de usuários e vídeos favoritos\n");
        printf("12. Relatório de popularidade dos vídeos\n");
        printf("0. Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &option);
        getchar();
        printf("\n");

        switch (option) {
            case 1: add_video(); break;
            case 2: add_user(); break;
            case 3: update_video(); break;
            case 4: update_user(); break;
            case 5: show_video(); break;
            case 6: show_user(); break;
            case 7: list_all_videos(); break;
            case 8: list_all_users(); break;
            case 9: remove_video(); break;
            case 10: remove_user(); break;
            case 11: report_users_favorites(); break;
            case 12: report_videos_popularity(); break;
            case 0: printf("Saindo...\n"); break;
            default: printf("Opção inválida. Tente novamente.\n"); break;
        }
        printf("\n");
    } while (option != 0);

    return 0;
}