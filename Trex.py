# ============================================================
# T-REX JUNGLE SCENE GENERATOR (PYTHON - NO EXTRA INSTALL)
# Uses matplotlib for pseudo-realistic rendering
# ============================================================

import matplotlib.pyplot as plt
import numpy as np
import random
import math

# ─────────────────────────────────────────────
# GLOBAL SETTINGS
# ─────────────────────────────────────────────
WIDTH = 12
HEIGHT = 7

np.random.seed(42)
random.seed(42)

fig, ax = plt.subplots(figsize=(WIDTH, HEIGHT))

# ─────────────────────────────────────────────
# UTILITY FUNCTIONS
# ─────────────────────────────────────────────
def lerp(a, b, t):
    return a + (b - a) * t

def clamp(x, a, b):
    return max(a, min(b, x))

# ─────────────────────────────────────────────
# SKY GRADIENT
# ─────────────────────────────────────────────
def draw_sky():
    for i in range(200):
        t = i / 200
        r = lerp(0.05, 0.2, t)
        g = lerp(0.15, 0.5, t)
        b = lerp(0.05, 0.2, t)
        ax.axhspan(t, t + 0.005, color=(r, g, b), linewidth=0)

# ─────────────────────────────────────────────
# SUN + GLOW
# ─────────────────────────────────────────────
def draw_sun():
    for i in range(10):
        alpha = 0.05 * (1 - i / 10)
        sun = plt.Circle((0.8, 0.8), 0.08 + i * 0.01,
                         color='yellow', alpha=alpha)
        ax.add_patch(sun)

# ─────────────────────────────────────────────
# FOG LAYERS
# ─────────────────────────────────────────────
def draw_fog():
    for i in range(5):
        y = 0.4 + i * 0.05
        alpha = 0.05 + i * 0.01
        ax.fill_between([0, 1], y, y + 0.1,
                        color=(0.5, 0.7, 0.5, alpha))

# ─────────────────────────────────────────────
# GROUND TEXTURE
# ─────────────────────────────────────────────
def draw_ground():
    ax.fill_between([0, 1], 0, 0.3, color='#3b2f2f')

    # texture dots
    for i in range(500):
        x = random.random()
        y = random.uniform(0, 0.3)
        c = random.uniform(0.1, 0.3)
        ax.plot(x, y, '.', color=(c, c*0.8, c*0.5), markersize=1)

# ─────────────────────────────────────────────
# TREES (MULTI-LAYER)
# ─────────────────────────────────────────────
def draw_tree(x, scale, depth):
    trunk_height = 0.2 * scale
    trunk_width = 0.01 * scale

    # trunk
    ax.add_patch(plt.Rectangle(
        (x, 0.3), trunk_width, trunk_height,
        color=(0.3*depth, 0.2*depth, 0.1*depth)
    ))

    # leaves layers
    for i in range(3):
        radius = 0.05 * scale * (1 - i*0.2)
        ax.add_patch(plt.Circle(
            (x + trunk_width/2, 0.3 + trunk_height + i*0.02),
            radius,
            color=(0.1, 0.4 + depth*0.3, 0.1)
        ))

def draw_forest():
    for i in range(30):
        x = random.random()
        scale = random.uniform(0.5, 1.5)
        depth = random.uniform(0.5, 1.0)
        draw_tree(x, scale, depth)

# ─────────────────────────────────────────────
# SUN RAYS
# ─────────────────────────────────────────────
def draw_sun_rays():
    for i in range(8):
        x = 0.8 + (i - 4) * 0.03
        ax.fill([x, x+0.05, x+0.1],
                [0.8, 0.5, 0.8],
                color=(1,1,0,0.05))

# ─────────────────────────────────────────────
# HUMAN FIGURE
# ─────────────────────────────────────────────
def draw_human(x, y, scale):
    # head
    ax.add_patch(plt.Circle((x, y+0.04*scale), 0.01*scale, color='white'))

    # body
    ax.plot([x, x], [y, y+0.04*scale], color='white')

    # arms
    ax.plot([x-0.01*scale, x, x+0.01*scale],
            [y+0.02*scale, y+0.04*scale, y+0.02*scale],
            color='white')

    # legs
    ax.plot([x, x-0.01*scale], [y, y-0.03*scale], color='white')
    ax.plot([x, x+0.01*scale], [y, y-0.03*scale], color='white')

def draw_humans():
    for i in range(3):
        draw_human(0.2 + i*0.05, 0.32, 1)

# ─────────────────────────────────────────────
# T-REX SILHOUETTE (DETAILED)
# ─────────────────────────────────────────────
def draw_trex():
    body = np.array([
        [0.45,0.3],[0.5,0.45],[0.6,0.5],
        [0.65,0.45],[0.6,0.35],[0.55,0.32]
    ])
    ax.fill(body[:,0], body[:,1], color='black')

    # head
    head = np.array([
        [0.6,0.5],[0.68,0.52],[0.7,0.48],
        [0.66,0.45]
    ])
    ax.fill(head[:,0], head[:,1], color='black')

    # tail
    tail = np.array([
        [0.45,0.3],[0.35,0.35],[0.3,0.32]
    ])
    ax.fill(tail[:,0], tail[:,1], color='black')

    # legs
    ax.plot([0.52,0.5],[0.3,0.25],color='black',linewidth=3)
    ax.plot([0.55,0.57],[0.3,0.25],color='black',linewidth=3)

# ─────────────────────────────────────────────
# PARTICLE EFFECT (DUST)
# ─────────────────────────────────────────────
def draw_particles():
    for i in range(200):
        x = random.uniform(0.4, 0.6)
        y = random.uniform(0.25, 0.4)
        ax.plot(x, y, '.', color=(0.6,0.5,0.3,0.3), markersize=1)

# ─────────────────────────────────────────────
# FINAL COMPOSITION
# ─────────────────────────────────────────────
def render_scene():
    draw_sky()
    draw_sun()
    draw_sun_rays()
    draw_fog()
    draw_forest()
    draw_ground()
    draw_particles()
    draw_humans()
    draw_trex()

    ax.set_xlim(0,1)
    ax.set_ylim(0,1)
    ax.axis('off')

    plt.savefig("trex_realistic.png", dpi=300, bbox_inches='tight')
    plt.show()

# ─────────────────────────────────────────────
# MAIN
# ─────────────────────────────────────────────
if __name__ == "__main__":
    render_scene()