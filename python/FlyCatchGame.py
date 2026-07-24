import pygame
import random
import math
import sys

# Constants
SCREEN_WIDTH = 800
SCREEN_HEIGHT = 600
SPIDER_RADIUS = 25
SPIDER_SPEED = 3
FLY_RADIUS = 10
GAME_TITLE = "Fly Catch"

# Initialize Pygame
pygame.init()
screen = pygame.display.set_mode((SCREEN_WIDTH, SCREEN_HEIGHT))
pygame.display.set_caption(GAME_TITLE)
clock = pygame.time.Clock()

# Spider starting position
spider_x = SCREEN_WIDTH // 2
spider_y = SCREEN_HEIGHT // 2

# Fly setup
fly_x = random.randint(0, SCREEN_WIDTH)
fly_y = random.randint(0, SCREEN_HEIGHT)
fly_appeared = False
appear_at = pygame.time.get_ticks() + 1000 + random.randint(0, 2000)
escape_at = 0
score = 0

def circles_intersect(x1, y1, r1, x2, y2, r2):
    return math.hypot(x1 - x2, y1 - y2) < (r1 + r2)

# Main game loop
running = True
while running:
    current_time = pygame.time.get_ticks()

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    keys = pygame.key.get_pressed()
    if keys[pygame.K_RIGHT] and spider_x + SPIDER_RADIUS < SCREEN_WIDTH:
        spider_x += SPIDER_SPEED
    if keys[pygame.K_LEFT] and spider_x - SPIDER_RADIUS > 0:
        spider_x -= SPIDER_SPEED
    if keys[pygame.K_DOWN] and spider_y + SPIDER_RADIUS < SCREEN_HEIGHT:
        spider_y += SPIDER_SPEED
    if keys[pygame.K_UP] and spider_y - SPIDER_RADIUS > 0:
        spider_y -= SPIDER_SPEED

    if not fly_appeared and current_time > appear_at:
        fly_appeared = True
        fly_x = random.randint(0, SCREEN_WIDTH)
        fly_y = random.randint(0, SCREEN_HEIGHT)
        escape_at = current_time + 2000 + random.randint(0, 5000)
    elif fly_appeared and current_time > escape_at:
        fly_appeared = False
        appear_at = current_time + 1000 + random.randint(0, 2000)

    if fly_appeared and circles_intersect(spider_x, spider_y, SPIDER_RADIUS, fly_x, fly_y, FLY_RADIUS):
        fly_appeared = False
        appear_at = current_time + 1000 + random.randint(0, 2000)
        score += 1

    screen.fill((255, 255, 255))
    pygame.draw.circle(screen, (0, 0, 0), (spider_x, spider_y), SPIDER_RADIUS)
    if fly_appeared:
        pygame.draw.circle(screen, (0, 128, 0), (fly_x, fly_y), FLY_RADIUS)

    font = pygame.font.SysFont("Arial", 20)
    score_text = font.render(f"Score: {score}", True, (255, 0, 0))
    screen.blit(score_text, (10, 10))

    pygame.display.flip()
    clock.tick(60)

pygame.quit()
sys.exit()
