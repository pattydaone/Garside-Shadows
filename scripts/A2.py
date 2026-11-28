# Written by Menna E.
#
# Subject to a different license than the rest of this repo

import plotly.graph_objects as go
import numpy as np
from math import sqrt
from group import *

# Affine Reflection Matrix for Ã₂
def reflection_matrix(v, d):
    """
    Given a unit normal vector v (2d) and offset d defining the reflection
    { x : x·v = d }, return the 3×3 affine reflection matrix M such that
      r(x) = M · x.
    """
    A = np.eye(2) - 2 * np.outer(v, v)
    t = 2 * d * v
    M = np.eye(3)
    M[:2, :2] = A
    M[:2, 2] = t
    return M

# Define the Reflections for Ã₂:
# Reflection s: line y = sqrt(3)*x.
v_t = np.array([sqrt(3)/2, -1/2])
d_t = 0
M_t = reflection_matrix(v_t, d_t)

# Reflection t: line y = -sqrt(3)*x + sqrt(3).
v_u = np.array([sqrt(3)/2, 1/2])
d_u = sqrt(3)/2
M_u = reflection_matrix(v_u, d_u)

# Reflection u: line y = 0.
v_s = np.array([0, 1])
d_s = 0
M_s = reflection_matrix(v_s, d_s)

# Reflection matrices dictionary
M_dict = {'s': M_s, 't': M_t, 'u': M_u}

# The identity transformation.
T_id = np.eye(3)

# Initial triangle (representing "e") for Ã₂.
initial_triangle = np.array([
    [0, 0],
    [1, 0],
    [0.5, sqrt(3)/2]
])
initial_triangle_h = np.hstack([initial_triangle, np.ones((3, 1))])

# Helper functions for homogeneous coordinates
def to_homogeneous(pts):
    return np.hstack([pts, np.ones((pts.shape[0], 1))])

def from_homogeneous(pts_h):
    return pts_h[:, :2] / pts_h[:, 2].reshape(-1, 1)

def apply_transformation(T, pts_h):
    return from_homogeneous((T @ pts_h.T).T)

# Efficient tiling generation using BFS with duplicate pruning.
def generate_tiling_efficient(max_depth):
    """
    Generate the tiling for Ã₂ up to max_depth reflections using an
    iterative breadth-first search. Duplicate transformations are pruned
    using a key built from np.round(T, 5).
    """
    transformations = {}  # key: rounded transformation tuple → (word, T)
    queue = [(T_id, '')]   # start with the identity transformation and empty word
    
    for depth in range(max_depth + 1):
        next_queue = []
        for T, word in queue:
            # Create a key using 5-decimal rounding.
            key = tuple(np.round(T, 5).flatten())
            if key in transformations:
                # If a duplicate is found, keep the word that is shorter
                # (or lexicographically smaller if lengths are equal).
                existing_word, _ = transformations[key]
                if len(word) < len(existing_word) or (len(word) == len(existing_word) and word < existing_word):
                    transformations[key] = (word, T)
                continue
            transformations[key] = (word, T)
            
            # Only extend further if we haven't reached max_depth.
            if depth < max_depth:
                for letter in ['s', 't', 'u']:
                    new_T = M_dict[letter] @ T
                    new_word = word + letter
                    next_queue.append((new_T, new_word))
        queue = next_queue
    
    # Return a mapping from word to transformation.
    return {word: T for word, T in transformations.values()}

# Generate tiles (adjust max_depth as needed)
tiles = generate_tiling_efficient(20)

highlight_words = []
with open("./points.txt") as f:
    read = f.read()
    highlight_words = read.split('\n')
    highlight_words.pop()

input_highlight_words = []
with open("./inputPoints.txt") as f:
    read = f.read()
    input_highlight_words = read.split('\n')
    input_highlight_words.pop()

fig = go.Figure()
for word, T in tiles.items():
    tri = apply_transformation(T, initial_triangle_h)
    display_word = word[::-1] if word else 'e'
    wordAsPoint = wordToPoint(display_word).asString()
    color = 'whitesmoke'
    if display_word == 'e':
        color = 'gray'
    if wordAsPoint in highlight_words:
        color = 'lightpink'
    if wordAsPoint in input_highlight_words:
        color = 'lightblue'

    fig.add_trace(go.Scatter(
        x=np.append(tri[:, 0], tri[0, 0]),
        y=np.append(tri[:, 1], tri[0, 1]),
        fill="toself",
        fillcolor=color,
        line=dict(color='black', width=0.5),
        hoverinfo="text",
        text=display_word,
        mode="lines"
    ))

# Add hyperplane lines (based on Ã₂ geometry).
hyperplane_length = 10
fig.add_shape(
    type="line",
    x0=-hyperplane_length,
    y0=-hyperplane_length * sqrt(3),
    x1=hyperplane_length,
    y1=hyperplane_length * sqrt(3),
    line=dict(color="black", width=3)
)
fig.add_shape(
    type="line",
    x0=-hyperplane_length,
    y0=sqrt(3) * (1 + hyperplane_length),
    x1=hyperplane_length,
    y1=sqrt(3) * (1 - hyperplane_length),
    line=dict(color="black", width=3)
)
fig.add_shape(
    type="line",
    x0=-hyperplane_length,
    y0=0,
    x1=hyperplane_length,
    y1=0,
    line=dict(color="black", width=3)
)

# Final figure layout.
fig.update_layout(
    title="Ã₂ Coxeter Complex",
    showlegend=False,
    xaxis=dict(showgrid=False, range=[-7, 7]),
    yaxis=dict(showgrid=False, range=[-7, 7], scaleanchor="x"),
    plot_bgcolor='white',
    hovermode='closest',
    width=800,
    height=800
)
fig.add_annotation(
    x=0.5, y=sqrt(3)/6, text="e", showarrow=False,
    font=dict(size=18, color="darkred")
)
fig.show()
