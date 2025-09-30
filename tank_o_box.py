import pygame
import sys
import math
import random

# --- Constants ---
SCREEN_WIDTH = 1080
SCREEN_HEIGHT = 720
FPS = 60

# --- Level Definitions ---
LEVELS = [
    {
        "level": 1,
        "enemies": {"grunt": 3},
        "walls": [
            # Simple open map with some obstacles
            (150, 150, 400, 20),
            (800, 300, 20, 300),
            (200, 500, 500, 20),
        ]
    },
    {
        "level": 2,
        "enemies": {"grunt": 2, "scout": 2},
        "walls": [
            # More complex maze
            (100, 100, 20, 520),
            (100, 100, 880, 20),
            (960, 100, 20, 520),
            (100, 600, 880, 20),
            (250, 250, 580, 20),
            (250, 250, 20, 200),
            (810, 250, 20, 200),
            (250, 450, 580, 20),
        ]
    },
    {
        "level": 3,
        "enemies": {"grunt": 1, "scout": 2, "heavy": 1},
        "walls": [
            # Tight corridors
            (200, 80, 20, 300), (200, 480, 20, 200),
            (860, 80, 20, 300), (860, 480, 20, 200),
            (350, 200, 380, 20),
            (350, 500, 380, 20),
            (530, 0, 20, 150), (530, 570, 20, 150),
        ]
    },
    {
        "level": "multiplayer",
        "enemies": {},
        "walls": [
            # Symmetrical map
            (250, 150, 20, 420),
            (810, 150, 20, 420),
            (400, 0, 20, 250),
            (660, 470, 20, 250),
            (400, 350, 280, 20),
        ]
    }
]

# Colors
BLACK = (0, 0, 0)
WHITE = (255, 255, 255)
GREEN = (0, 255, 0)
BLUE = (0, 0, 255)
RED = (255, 0, 0)
DARK_RED = (139, 0, 0)
PURPLE = (128, 0, 128)
GRAY = (128, 128, 128)
DARK_GRAY = (64, 64, 64)
YELLOW = (255, 255, 0)

# --- Game Classes ---

class Game:
    """
    Main game class to manage game states, events, and rendering.
    """
    def __init__(self):
        pygame.init()
        self.screen = pygame.display.set_mode((SCREEN_WIDTH, SCREEN_HEIGHT))
        pygame.display.set_caption("Tank-o-box")
        self.clock = pygame.time.Clock()
        self.running = True
        self.gamemode = 'main_menu' # Start at the main menu
        self.current_level = 0
        self.score = 0
        self.font_name = pygame.font.match_font('arial')
        self.high_scores = []
        self.load_high_scores()

    def load_high_scores(self):
        try:
            with open('high_scores.txt', 'r') as f:
                for line in f:
                    name, score = line.strip().split(',')
                    self.high_scores.append((name, int(score)))
            # Sort scores descending
            self.high_scores.sort(key=lambda x: x[1], reverse=True)
            self.high_scores = self.high_scores[:5] # Keep top 5
        except FileNotFoundError:
            pass # No scores yet

    def save_high_scores(self):
        with open('high_scores.txt', 'w') as f:
            for name, score in self.high_scores:
                f.write(f"{name},{score}\n")

    def check_high_score(self, score):
        if len(self.high_scores) < 5 or score > self.high_scores[-1][1]:
            return True
        return False

    def add_high_score(self, name, score):
        self.high_scores.append((name, score))
        self.high_scores.sort(key=lambda x: x[1], reverse=True)
        self.high_scores = self.high_scores[:5]
        self.save_high_scores()

    def run(self):
        while self.running:
            self.events()
            self.update()
            self.draw()
            self.clock.tick(FPS)
        pygame.quit()
        sys.exit()

    def events(self):
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                self.running = False

    def update(self):
        pass

    def draw(self):
        self.screen.fill(BLACK)
        pygame.display.flip()

class Wall(pygame.sprite.Sprite):
    """
    Class for indestructible walls in the game.
    """
    def __init__(self, x, y, width, height):
        super().__init__()
        self.image = pygame.Surface([width, height])
        self.image.fill(DARK_GRAY)
        self.rect = self.image.get_rect()
        self.rect.topleft = (x, y)

class Explosion(pygame.sprite.Sprite):
    """
    An explosion animation sprite.
    """
    def __init__(self, center):
        super().__init__()
        self.size = 10
        self.image = pygame.Surface((self.size * 2, self.size * 2), pygame.SRCALPHA)
        pygame.draw.circle(self.image, YELLOW, (self.size, self.size), self.size)
        self.rect = self.image.get_rect(center=center)
        self.spawn_time = pygame.time.get_ticks()
        self.lifetime = 200 # ms
        self.max_size = 60

    def update(self, *args):
        now = pygame.time.get_ticks()
        elapsed = now - self.spawn_time
        if elapsed > self.lifetime:
            self.kill()
            return

        progress = elapsed / self.lifetime
        self.size = 10 + int(progress * (self.max_size - 10))
        alpha = 255 - int(progress * 255)

        self.image = pygame.Surface((self.size * 2, self.size * 2), pygame.SRCALPHA)
        pygame.draw.circle(self.image, (255, 255, 0, alpha), (self.size, self.size), self.size)
        self.rect = self.image.get_rect(center=self.rect.center)

class Bullet(pygame.sprite.Sprite):
    """
    Represents a bullet fired by a tank.
    """
    def __init__(self, x, y, direction_vector, damage=10):
        super().__init__()
        self.image = pygame.Surface((8, 8), pygame.SRCALPHA)
        pygame.draw.circle(self.image, WHITE, (4, 4), 4)
        self.rect = self.image.get_rect(center=(x, y))
        self.speed = 15
        self.pos = pygame.math.Vector2(x, y)
        self.vel = direction_vector * self.speed
        self.spawn_time = pygame.time.get_ticks()
        self.lifetime = 2000 # milliseconds
        self.damage = damage

    def update(self, walls):
        self.pos += self.vel
        self.rect.center = self.pos

        # Check for collision with walls
        if pygame.sprite.spritecollideany(self, walls):
            self.kill()

        # Kill after lifetime expires or if off-screen
        if pygame.time.get_ticks() - self.spawn_time > self.lifetime:
            self.kill()
        if not pygame.Rect(-100, -100, SCREEN_WIDTH + 200, SCREEN_HEIGHT + 200).contains(self.rect):
            self.kill()

class Tank(pygame.sprite.Sprite):
    """
    Base class for all tanks (Player and Enemies).
    """
    def __init__(self, x, y, color, base_image, turret_image):
        super().__init__()
        self.original_image = base_image
        self.image = self.original_image.copy()
        self.rect = self.image.get_rect(center=(x, y))
        self.original_turret = turret_image
        self.turret_image = self.original_turret.copy()

        self.health = 100
        self.speed = 3
        self.angle = 0
        self.turret_angle = 0
        self.pos = pygame.math.Vector2(x, y)
        self.max_health = 100

    def take_damage(self, amount):
        self.health -= amount
        if self.health <= 0:
            self.health = 0
            self.kill()
            return True # Indicates death
        return False

    def draw(self, screen):
        screen.blit(self.image, self.rect.topleft)

        # Draw turret
        rotated_turret = pygame.transform.rotate(self.original_turret, -self.turret_angle)
        turret_rect = rotated_turret.get_rect(center=self.rect.center)
        screen.blit(rotated_turret, turret_rect.topleft)


    def update(self):
        pass

class Player1(Tank):
    """
    Player 1 controlled tank (WASD + Space).
    """
    def __init__(self, x, y):
        tank_body_img = pygame.Surface((40, 50), pygame.SRCALPHA)
        pygame.draw.rect(tank_body_img, GREEN, (0, 0, 40, 50))
        turret_img = pygame.Surface((8, 30), pygame.SRCALPHA)
        pygame.draw.rect(turret_img, (60, 60, 60), (0, 0, 8, 30))

        super().__init__(x, y, GREEN, tank_body_img, turret_img)
        self.rotation_speed = 3
        self.last_shot_time = 0
        self.base_shoot_delay = 500
        self.shoot_delay = self.base_shoot_delay
        self.base_speed = 3
        self.speed = self.base_speed
        self.wins = 0
        self.power_up_duration = 8000
        self.rapid_fire_end_time = 0
        self.speed_boost_end_time = 0

    def activate_rapid_fire(self):
        self.shoot_delay = self.base_shoot_delay // 2
        self.rapid_fire_end_time = pygame.time.get_ticks() + self.power_up_duration

    def activate_speed_boost(self):
        self.speed = self.base_speed * 1.5
        self.speed_boost_end_time = pygame.time.get_ticks() + self.power_up_duration

    def shoot(self, all_sprites, bullets):
        now = pygame.time.get_ticks()
        if now - self.last_shot_time > self.shoot_delay:
            self.last_shot_time = now
            direction = pygame.math.Vector2(1, 0).rotate(self.turret_angle)
            muzzle_pos = self.rect.center + direction * 25
            bullet = Bullet(muzzle_pos.x, muzzle_pos.y, direction)
            all_sprites.add(bullet)
            bullets.add(bullet)

    def update(self, walls, all_sprites, bullets, opponent_bullets=None):
        now = pygame.time.get_ticks()
        if self.shoot_delay != self.base_shoot_delay and now > self.rapid_fire_end_time:
            self.shoot_delay = self.base_shoot_delay
        if self.speed != self.base_speed and now > self.speed_boost_end_time:
            self.speed = self.base_speed

        self.handle_input(all_sprites, bullets)
        self.pos_before_move = self.pos
        self.rect.center = self.pos
        self.image = pygame.transform.rotate(self.original_image, -self.angle)
        self.rect = self.image.get_rect(center=self.rect.center)
        if pygame.sprite.spritecollideany(self, walls):
            self.pos = self.pos_before_move
            self.rect.center = self.pos

    def handle_input(self, all_sprites, bullets):
        keys = pygame.key.get_pressed()
        self.direction = pygame.math.Vector2(0, 0)
        if keys[pygame.K_a]: self.angle += self.rotation_speed
        if keys[pygame.K_d]: self.angle -= self.rotation_speed
        if keys[pygame.K_w]:
            self.direction = pygame.math.Vector2(math.sin(math.radians(-self.angle)), math.cos(math.radians(-self.angle)))
            self.pos += self.direction * self.speed
        if keys[pygame.K_s]:
            self.direction = pygame.math.Vector2(-math.sin(math.radians(-self.angle)), -math.cos(math.radians(-self.angle)))
            self.pos += self.direction * self.speed
        mouse_x, mouse_y = pygame.mouse.get_pos()
        rel_x, rel_y = mouse_x - self.rect.centerx, mouse_y - self.rect.centery
        self.turret_angle = (180 / math.pi) * -math.atan2(rel_y, rel_x) - 90
        if keys[pygame.K_SPACE]: self.shoot(all_sprites, bullets)

class Player2(Player1):
    """
    Player 2 controlled tank (Arrow Keys + Enter).
    """
    def __init__(self, x, y):
        super().__init__(x, y)
        tank_body_img = pygame.Surface((40, 50), pygame.SRCALPHA)
        pygame.draw.rect(tank_body_img, BLUE, (0, 0, 40, 50))
        self.original_image = tank_body_img
        self.image = self.original_image.copy()

    def handle_input(self, all_sprites, bullets):
        keys = pygame.key.get_pressed()
        self.direction = pygame.math.Vector2(0, 0)
        if keys[pygame.K_LEFT]: self.angle += self.rotation_speed
        if keys[pygame.K_RIGHT]: self.angle -= self.rotation_speed
        if keys[pygame.K_UP]:
            self.direction = pygame.math.Vector2(math.sin(math.radians(-self.angle)), math.cos(math.radians(-self.angle)))
            self.pos += self.direction * self.speed
        if keys[pygame.K_DOWN]:
            self.direction = pygame.math.Vector2(-math.sin(math.radians(-self.angle)), -math.cos(math.radians(-self.angle)))
            self.pos += self.direction * self.speed
        # Turret also controlled by keys for P2
        if keys[pygame.K_KP4]: self.turret_angle += self.rotation_speed * 2
        if keys[pygame.K_KP6]: self.turret_angle -= self.rotation_speed * 2
        if keys[pygame.K_RETURN]: self.shoot(all_sprites, bullets)

class Enemy(Tank):
    """
    Base class for AI-controlled tanks.
    """
    def __init__(self, x, y, color, base_image, turret_image):
        super().__init__(x, y, color, base_image, turret_image)
        self.move_timer = 0
        self.move_interval = random.randint(1000, 3000) # ms
        self.direction = pygame.math.Vector2(0, 0)

    def update(self, walls, player, all_sprites, bullets):
        # Basic random movement
        now = pygame.time.get_ticks()
        if now - self.move_timer > self.move_interval:
            self.move_timer = now
            self.move_interval = random.randint(1000, 3000)
            self.angle = random.randint(0, 360)
            self.direction = pygame.math.Vector2(math.sin(math.radians(-self.angle)), math.cos(math.radians(-self.angle)))

        self.pos += self.direction * self.speed
        self.rect.center = self.pos

        # Rotate tank body
        self.image = pygame.transform.rotate(self.original_image, -self.angle)
        self.rect = self.image.get_rect(center=self.rect.center)

        # Collision with walls
        if pygame.sprite.spritecollideany(self, walls):
            self.pos -= self.direction * self.speed
            self.rect.center = self.pos

        # Aim at player
        rel_x, rel_y = player.rect.centerx - self.rect.centerx, player.rect.centery - self.rect.centery
        self.turret_angle = (180 / math.pi) * -math.atan2(rel_y, rel_x) - 90

class Grunt(Enemy):
    """
    A grunt enemy tank: moves randomly and fires infrequently.
    """
    def __init__(self, x, y):
        tank_body_img = pygame.Surface((45, 45), pygame.SRCALPHA)
        pygame.draw.rect(tank_body_img, DARK_RED, (0, 0, 45, 45))
        turret_img = pygame.Surface((8, 30), pygame.SRCALPHA)
        pygame.draw.rect(turret_img, (60, 60, 60), (0, 0, 8, 30))

        super().__init__(x, y, DARK_RED, tank_body_img, turret_img)
        self.health = 100
        self.speed = 1.5
        self.last_shot_time = 0
        self.shoot_delay = 2500 # Slower fire rate

    def update(self, walls, player, all_sprites, bullets):
        super().update(walls, player, all_sprites, bullets)
        # Shooting logic
        now = pygame.time.get_ticks()
        if now - self.last_shot_time > self.shoot_delay:
            self.shoot(all_sprites, bullets)
            self.last_shot_time = now

    def shoot(self, all_sprites, bullets):
        direction = pygame.math.Vector2(1, 0).rotate(self.turret_angle)
        muzzle_pos = self.rect.center + direction * 25
        bullet = Bullet(muzzle_pos.x, muzzle_pos.y, direction)
        all_sprites.add(bullet)
        bullets.add(bullet)

class Scout(Enemy):
    """
    A scout enemy: faster, less health, higher fire rate.
    """
    def __init__(self, x, y):
        tank_body_img = pygame.Surface((35, 45), pygame.SRCALPHA)
        pygame.draw.rect(tank_body_img, PURPLE, (0, 0, 35, 45))
        turret_img = pygame.Surface((6, 28), pygame.SRCALPHA)
        pygame.draw.rect(turret_img, (60, 60, 60), (0, 0, 6, 28))

        super().__init__(x, y, PURPLE, tank_body_img, turret_img)
        self.health = 75
        self.speed = 3.5 # Faster than player
        self.last_shot_time = 0
        self.shoot_delay = 1200 # Faster fire rate

    def update(self, walls, player, all_sprites, bullets):
        super().update(walls, player, all_sprites, bullets)
        now = pygame.time.get_ticks()
        if now - self.last_shot_time > self.shoot_delay:
            self.shoot(all_sprites, bullets)
            self.last_shot_time = now

    def shoot(self, all_sprites, bullets):
        direction = pygame.math.Vector2(1, 0).rotate(self.turret_angle)
        muzzle_pos = self.rect.center + direction * 25
        bullet = Bullet(muzzle_pos.x, muzzle_pos.y, direction, damage=8) # Less damage
        all_sprites.add(bullet)
        bullets.add(bullet)

class Heavy(Enemy):
    """
    A heavy enemy: slow, high health, high damage.
    """
    def __init__(self, x, y):
        tank_body_img = pygame.Surface((55, 55), pygame.SRCALPHA)
        pygame.draw.rect(tank_body_img, GRAY, (0, 0, 55, 55))
        turret_img = pygame.Surface((12, 35), pygame.SRCALPHA)
        pygame.draw.rect(turret_img, (40, 40, 40), (0, 0, 12, 35))

        super().__init__(x, y, GRAY, tank_body_img, turret_img)
        self.health = 200
        self.speed = 1 # Slower than player
        self.last_shot_time = 0
        self.shoot_delay = 3500 # Slow fire rate

    def update(self, walls, player, all_sprites, bullets):
        super().update(walls, player, all_sprites, bullets)
        now = pygame.time.get_ticks()
        if now - self.last_shot_time > self.shoot_delay:
            self.shoot(all_sprites, bullets)
            self.last_shot_time = now

    def shoot(self, all_sprites, bullets):
        direction = pygame.math.Vector2(1, 0).rotate(self.turret_angle)
        muzzle_pos = self.rect.center + direction * 30
        bullet = Bullet(muzzle_pos.x, muzzle_pos.y, direction, damage=20) # Double damage
        all_sprites.add(bullet)
        bullets.add(bullet)

class PowerUp(pygame.sprite.Sprite):
    """
    Base class for power-ups.
    """
    def __init__(self, center):
        super().__init__()
        self.rect = self.image.get_rect(center=center)
        self.spawn_time = pygame.time.get_ticks()
        self.lifetime = 10000 # 10 seconds

    def update(self, *args):
        if pygame.time.get_ticks() - self.spawn_time > self.lifetime:
            self.kill()

class HealthPack(PowerUp):
    def __init__(self, center):
        self.image = pygame.Surface((30, 30), pygame.SRCALPHA)
        pygame.draw.rect(self.image, GREEN, (10, 0, 10, 30))
        pygame.draw.rect(self.image, GREEN, (0, 10, 30, 10))
        super().__init__(center)

    def apply(self, player):
        player.health = min(player.max_health, player.health + player.max_health * 0.5)
        self.kill()

class RapidFire(PowerUp):
    def __init__(self, center):
        self.image = pygame.Surface((30, 30), pygame.SRCALPHA)
        pygame.draw.polygon(self.image, YELLOW, [(15, 0), (20, 12), (30, 15), (15, 30), (10, 18), (0, 15)])
        super().__init__(center)

    def apply(self, player):
        player.activate_rapid_fire()
        self.kill()

class SpeedBoost(PowerUp):
    def __init__(self, center):
        self.image = pygame.Surface((30, 30), pygame.SRCALPHA)
        pygame.draw.polygon(self.image, BLUE, [(15, 0), (30, 30), (15, 20), (0, 30)])
        super().__init__(center)

    def apply(self, player):
        player.activate_speed_boost()
        self.kill()

def draw_text(surface, text, size, x, y, color, font_name):
    font = pygame.font.Font(font_name, size)
    text_surface = font.render(text, True, color)
    text_rect = text_surface.get_rect()
    text_rect.midtop = (x, y)
    surface.blit(text_surface, text_rect)

def button(screen, text, x, y, width, height, inactive_color, active_color, action=None):
    mouse = pygame.mouse.get_pos()
    click = pygame.mouse.get_pressed()

    if x + width > mouse[0] > x and y + height > mouse[1] > y:
        pygame.draw.rect(screen, active_color, (x, y, width, height))
        if click[0] == 1 and action is not None:
            action()
    else:
        pygame.draw.rect(screen, inactive_color, (x, y, width, height))

    draw_text(screen, text, 20, x + (width / 2), y + (height / 2) - 10, BLACK, pygame.font.match_font('arial'))

# --- Main Execution ---
if __name__ == '__main__':
    game = Game()

    # --- Sprite Groups ---
    all_sprites = pygame.sprite.Group()
    walls = pygame.sprite.Group()
    bullets_p1 = pygame.sprite.Group()
    bullets_p2 = pygame.sprite.Group()
    enemies = pygame.sprite.Group()
    powerups = pygame.sprite.Group()
    players = pygame.sprite.Group()

    player1 = Player1(100, SCREEN_HEIGHT // 2)
    player2 = Player2(SCREEN_WIDTH - 100, SCREEN_HEIGHT // 2)

    # --- Game State Functions ---
    def start_single_player():
        game.gamemode = 'single_player'
        game.current_level = 0
        game.score = 0
        all_sprites.empty()
        players.empty()
        players.add(player1)
        all_sprites.add(player1)
        player1.health = player1.max_health
        player1.pos = pygame.math.Vector2(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2)
        load_level(1)

    def start_multiplayer():
        game.gamemode = 'multiplayer'
        all_sprites.empty()
        players.empty()
        players.add(player1, player2)
        all_sprites.add(player1, player2)
        player1.wins = 0
        player2.wins = 0
        reset_round()
        load_level('multiplayer')

    def show_high_scores():
        game.gamemode = 'high_scores'

    def quit_game():
        game.running = False

    # --- Level Management ---
    def load_level(level_id):
        for group in [walls, enemies, bullets_p1, bullets_p2, powerups]: group.empty()
        for sprite in all_sprites:
            if sprite not in players: sprite.kill()
        level_data = next((l for l in LEVELS if l['level'] == level_id), None)
        if not level_data: return
        for w in level_data["walls"]: all_sprites.add(Wall(*w)); walls.add(Wall(*w))
        boundary_walls = [Wall(0,0,SCREEN_WIDTH,20), Wall(0,SCREEN_HEIGHT-20,SCREEN_WIDTH,20), Wall(0,0,20,SCREEN_HEIGHT), Wall(SCREEN_WIDTH-20,0,20,SCREEN_HEIGHT)]
        for w in boundary_walls: all_sprites.add(w); walls.add(w)
        if game.gamemode == 'single_player':
            for e_type, count in level_data.get("enemies", {}).items():
                for _ in range(count):
                    while True:
                        x, y = random.randint(50, SCREEN_WIDTH-50), random.randint(50, SCREEN_HEIGHT-50)
                        temp_rect = pygame.Rect(x-25, y-25, 50, 50)
                        if not any(w.rect.colliderect(temp_rect) for w in walls) and not player1.rect.colliderect(temp_rect): break
                    enemy = {"grunt":Grunt,"scout":Scout,"heavy":Heavy}.get(e_type)(x, y)
                    if enemy: all_sprites.add(enemy); enemies.add(enemy)

    def spawn_powerup(pos):
        p = random.choice([HealthPack, RapidFire, SpeedBoost])(pos)
        all_sprites.add(p); powerups.add(p)

    def handle_collisions_sp():
        if player1.take_damage(len(pygame.sprite.spritecollide(player1, bullets_p2, True))): game.gamemode = 'game_over'
        for enemy in list(enemies):
            hits = pygame.sprite.spritecollide(enemy, bullets_p1, True)
            if hits and enemy.take_damage(sum(h.damage for h in hits)):
                all_sprites.add(Explosion(enemy.rect.center)); game.score += 100
                if random.random() < 0.25: spawn_powerup(enemy.rect.center)
        for p in pygame.sprite.spritecollide(player1, powerups, True): p.apply(player1)

    def handle_collisions_mp():
        if player2.take_damage(len(pygame.sprite.spritecollide(player2, bullets_p1, True))): all_sprites.add(Explosion(player2.rect.center)); player1.wins+=1; reset_round()
        if player1.take_damage(len(pygame.sprite.spritecollide(player1, bullets_p2, True))): all_sprites.add(Explosion(player1.rect.center)); player2.wins+=1; reset_round()

    def reset_round():
        if player1.wins >= 5 or player2.wins >= 5: game.gamemode = 'main_menu'
        player1.health, player2.health = player1.max_health, player2.max_health
        player1.pos, player2.pos = pygame.math.Vector2(100, SCREEN_HEIGHT//2), pygame.math.Vector2(SCREEN_WIDTH-100, SCREEN_HEIGHT//2)
        for b in list(bullets_p1) + list(bullets_p2): b.kill()

    def check_level_completion():
        if game.gamemode == 'single_player' and not enemies:
            game.current_level += 1
            non_mp_levels = [l for l in LEVELS if isinstance(l['level'], int)]
            if game.current_level < len(non_mp_levels):
                load_level(game.current_level + 1)
                player1.pos = pygame.math.Vector2(SCREEN_WIDTH/2, SCREEN_HEIGHT/2); player1.health = player1.max_health
            else: game.gamemode = 'game_over'

    def draw_hud(screen):
        if game.gamemode == 'single_player':
            draw_text(screen, f"Score: {game.score}", 22, 60, 40, WHITE, game.font_name)
            draw_text(screen, f"Level: {game.current_level+1}", 22, SCREEN_WIDTH-60, 10, WHITE, game.font_name)
            pygame.draw.rect(screen, GREEN, (10, 10, 150 * (player1.health/player1.max_health), 20)); pygame.draw.rect(screen, WHITE, (10,10,150,20), 2)
        elif game.gamemode == 'multiplayer':
            draw_text(screen, f"P1 Wins: {player1.wins}", 30, 100, 40, GREEN, game.font_name)
            draw_text(screen, f"P2 Wins: {player2.wins}", 30, SCREEN_WIDTH-100, 40, BLUE, game.font_name)
            pygame.draw.rect(screen, GREEN, (10,10,150*(player1.health/player1.max_health),20)); pygame.draw.rect(screen, WHITE, (10,10,150,20), 2)
            pygame.draw.rect(screen, BLUE, (SCREEN_WIDTH-160,10,150*(player2.health/player2.max_health),20)); pygame.draw.rect(screen, WHITE, (SCREEN_WIDTH-160,10,150,20), 2)

    # --- Game Loop ---
    player_name = ""
    while game.running:
        game.clock.tick(FPS)
        for event in pygame.event.get():
            if event.type == pygame.QUIT: game.running = False
            if game.gamemode == 'enter_highscore':
                if event.type == pygame.KEYDOWN:
                    if event.key == pygame.K_RETURN:
                        game.add_high_score(player_name, game.score)
                        game.gamemode = 'high_scores'
                    elif event.key == pygame.K_BACKSPACE: player_name = player_name[:-1]
                    elif len(player_name) < 3: player_name += event.unicode.upper()

        game.screen.fill(BLACK)
        if game.gamemode == 'main_menu':
            draw_text(game.screen, "Tank-o-Box", 64, SCREEN_WIDTH / 2, 100, WHITE, game.font_name)
            button(game.screen, "Single Player", 440, 250, 200, 50, GREEN, (0,200,0), start_single_player)
            button(game.screen, "Local Multiplayer", 440, 320, 200, 50, BLUE, (0,0,200), start_multiplayer)
            button(game.screen, "High Scores", 440, 390, 200, 50, YELLOW, (200,200,0), show_high_scores)
            button(game.screen, "Quit", 440, 460, 200, 50, RED, (200,0,0), quit_game)
        elif game.gamemode in ['single_player', 'multiplayer']:
            all_sprites.update(walls, player1, all_sprites, bullets_p1 if game.gamemode == 'single_player' else bullets_p2)
            if game.gamemode == 'single_player':
                player1.update(walls, all_sprites, bullets_p1)
                enemies.update(walls, player1, all_sprites, bullets_p2)
                handle_collisions_sp()
                check_level_completion()
            else:
                player1.update(walls, all_sprites, bullets_p1)
                player2.update(walls, all_sprites, bullets_p2)
                handle_collisions_mp()
            bullets_p1.update(walls); bullets_p2.update(walls); powerups.update()
            all_sprites.draw(game.screen)
            for p in players: p.draw(game.screen)
            for e in enemies: e.draw(game.screen)
            draw_hud(game.screen)
        elif game.gamemode == 'game_over':
            draw_text(game.screen, "Game Over", 64, SCREEN_WIDTH/2, 200, RED, game.font_name)
            draw_text(game.screen, f"Final Score: {game.score}", 30, SCREEN_WIDTH/2, 300, WHITE, game.font_name)
            if game.check_high_score(game.score):
                game.gamemode = 'enter_highscore'
                player_name = ""
            else:
                button(game.screen, "Main Menu", 440, 400, 200, 50, GRAY, WHITE, lambda: setattr(game, 'gamemode', 'main_menu'))
        elif game.gamemode == 'enter_highscore':
            draw_text(game.screen, "New High Score!", 50, SCREEN_WIDTH/2, 150, YELLOW, game.font_name)
            draw_text(game.screen, "Enter Your Initials (3 chars)", 30, SCREEN_WIDTH/2, 250, WHITE, game.font_name)
            draw_text(game.screen, player_name, 60, SCREEN_WIDTH/2, 320, WHITE, game.font_name)
        elif game.gamemode == 'high_scores':
            draw_text(game.screen, "High Scores", 64, SCREEN_WIDTH/2, 100, YELLOW, game.font_name)
            for i, (name, score) in enumerate(game.high_scores):
                draw_text(game.screen, f"{i+1}. {name} - {score}", 30, SCREEN_WIDTH/2, 200 + i*40, WHITE, game.font_name)
            button(game.screen, "Main Menu", 440, 500, 200, 50, GRAY, WHITE, lambda: setattr(game, 'gamemode', 'main_menu'))

        pygame.display.flip()
    pygame.quit()
    sys.exit()