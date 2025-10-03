#include <GL/glut.h>
#include <cmath>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <sstream>
#include <algorithm>

const int WIDTH = 800;
const int HEIGHT = 600;
const float PI = 3.14159265f;
const int TANK_SIZE = 20;
const float BULLET_SPEED = 10.0f;
const int ENEMY_COUNT = 5;
const int MAX_HEALTH = 200;

struct Bullet {
    float x, y;
    float angle;
    bool active;
    bool ownerIsEnemy;
};

struct Tank {
    float x, y;
    float angle;
    bool alive;
};

Tank player = { WIDTH / 2.0f, HEIGHT / 2.0f, 0.0f, true };
std::vector<Bullet> bullets;
std::vector<Tank> enemies;
int score = 0;
int health = MAX_HEALTH;
bool keys[256] = { false };
bool gameOver = false;
bool gameWin = false;
int enemyFireCooldown = 0;

void drawText(float x, float y, const std::string& text) {
    glRasterPos2f(x, y);
    for (char c : text)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
}

void drawTank(float x, float y, float angle, bool isPlayer) {
    glPushMatrix();
    glTranslatef(x, y, 0);
    glRotatef(angle * 180 / PI, 0, 0, 1);
    glColor3f(isPlayer ? 0 : 1, isPlayer ? 1 : 0, 0); // Player: green, Enemy: red
    glBegin(GL_QUADS);
    glVertex2f(-TANK_SIZE / 2, -TANK_SIZE / 2);
    glVertex2f(TANK_SIZE / 2, -TANK_SIZE / 2);
    glVertex2f(TANK_SIZE / 2, TANK_SIZE / 2);
    glVertex2f(-TANK_SIZE / 2, TANK_SIZE / 2);
    glEnd();

    glColor3f(0, 0, 0); // Gun
    glBegin(GL_LINES);
    glVertex2f(0, 0);
    glVertex2f(TANK_SIZE, 0);
    glEnd();
    glPopMatrix();
}

void drawBullet(Bullet& b) {
    if (!b.active) return;
    glPushMatrix();
    glTranslatef(b.x, b.y, 0);
    glColor3f(b.ownerIsEnemy ? 1 : 1, b.ownerIsEnemy ? 0 : 1, 0); // Enemy: red-yellow
    glBegin(GL_QUADS);
    glVertex2f(-3, -3);
    glVertex2f(3, -3);
    glVertex2f(3, 3);
    glVertex2f(-3, 3);
    glEnd();
    glPopMatrix();
}

void fireBullet() {
    if (gameOver || gameWin) return;
    Bullet b;
    b.x = player.x + TANK_SIZE * cos(player.angle);
    b.y = player.y + TANK_SIZE * sin(player.angle);
    b.angle = player.angle;
    b.active = true;
    b.ownerIsEnemy = false;
    bullets.push_back(b);
}

void enemyFire(Tank& enemy) {
    Bullet b;
    b.x = enemy.x + TANK_SIZE * cos(enemy.angle);
    b.y = enemy.y + TANK_SIZE * sin(enemy.angle);
    b.angle = atan2(player.y - enemy.y, player.x - enemy.x);
    b.active = true;
    b.ownerIsEnemy = true;
    bullets.push_back(b);
}

void spawnEnemies() {
    enemies.clear();
    for (int i = 0; i < ENEMY_COUNT; i++) {
        Tank e;
        e.x = rand() % (WIDTH - 100) + 50;
        e.y = rand() % (HEIGHT - 100) + 50;
        e.angle = (rand() % 360) * PI / 180.0f;
        e.alive = true;
        enemies.push_back(e);
    }
}

bool checkCollision(float x1, float y1, float x2, float y2, float range) {
    float dx = x1 - x2;
    float dy = y1 - y2;
    return (dx * dx + dy * dy) <= (range * range);
}

void resetGame() {
    player = { WIDTH / 2.0f, HEIGHT / 2.0f, 0.0f, true };
    bullets.clear();
    score = 0;
    health = MAX_HEALTH;
    gameOver = false;
    gameWin = false;
    enemyFireCooldown = 0;
    spawnEnemies();
}

void update() {
    if (gameOver || gameWin) return;

    float speed = 4.0f;
    if (keys['w']) {
        player.x += speed * cos(player.angle);
        player.y += speed * sin(player.angle);
    }
    if (keys['s']) {
        player.x -= speed * cos(player.angle);
        player.y -= speed * sin(player.angle);
    }
    if (keys['a']) player.angle -= 0.07f;
    if (keys['d']) player.angle += 0.07f;

    // Clamp player inside window
    player.x = std::max(0.0f, std::min((float)WIDTH, player.x));
    player.y = std::max(0.0f, std::min((float)HEIGHT, player.y));

    for (auto& b : bullets) {
        if (b.active) {
            b.x += BULLET_SPEED * cos(b.angle);
            b.y += BULLET_SPEED * sin(b.angle);
            if (b.x < 0 || b.x > WIDTH || b.y < 0 || b.y > HEIGHT)
                b.active = false;
        }
    }

    enemyFireCooldown++;
    if (enemyFireCooldown > 60) {
        for (auto& e : enemies) {
            if (e.alive)
                enemyFire(e);
        }
        enemyFireCooldown = 0;
    }

    for (auto& e : enemies) {
        if (!e.alive) continue;

        e.x += 1.5f * cos(e.angle);
        e.y += 1.5f * sin(e.angle);
        if (e.x < 0 || e.x > WIDTH || e.y < 0 || e.y > HEIGHT)
            e.angle += PI;

        if (checkCollision(player.x, player.y, e.x, e.y, TANK_SIZE)) {
            gameOver = true;
        }

        for (auto& b : bullets) {
            if (b.active && !b.ownerIsEnemy && checkCollision(b.x, b.y, e.x, e.y, TANK_SIZE)) {
                b.active = false;
                e.alive = false;
                score += 10;
                if (score >= 50) {
                    gameWin = true;
                }
            }
        }
    }

    for (auto& b : bullets) {
        if (b.active && b.ownerIsEnemy && checkCollision(b.x, b.y, player.x, player.y, TANK_SIZE)) {
            b.active = false;
            health -= 5;
            if (health <= 0) {
                gameOver = true;
                health = 0;
            }
        }
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawTank(player.x, player.y, player.angle, true);

    for (auto& b : bullets)
        drawBullet(b);

    for (auto& e : enemies)
        if (e.alive)
            drawTank(e.x, e.y, e.angle, false);

    std::stringstream ss;
    ss << "Score: " << score << "  Health: " << health;
    glColor3f(1, 1, 1);
    drawText(10, HEIGHT - 20, ss.str());

    if (gameOver) {
        drawText(WIDTH / 2 - 50, HEIGHT / 2, "GAME OVER!");
        drawText(WIDTH / 2 - 100, HEIGHT / 2 - 30, "Press ENTER to continue...");
    }
    else if (gameWin) {
        drawText(WIDTH / 2 - 50, HEIGHT / 2, "YOU WIN!");
        drawText(WIDTH / 2 - 100, HEIGHT / 2 - 30, "Press ENTER to continue...");
    }

    glutSwapBuffers();
}

void timer(int) {
    update();
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0); // ~60 FPS
}

void keyboardDown(unsigned char key, int, int) {
    keys[key] = true;
    if (key == 32) // Spacebar
        fireBullet();
    else if ((gameOver || gameWin) && key == 13) // Enter
        resetGame();
}

void keyboardUp(unsigned char key, int, int) {
    keys[key] = false;
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WIDTH, 0, HEIGHT);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    srand(time(0));
    spawnEnemies();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutCreateWindow("OpenGL Tank Game");

    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0, WIDTH, 0, HEIGHT);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboardDown);
    glutKeyboardUpFunc(keyboardUp);
    glutIgnoreKeyRepeat(true); 
    glutTimerFunc(0, timer, 0);

    glutMainLoop();
    return 0;
}
