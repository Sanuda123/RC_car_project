import ollama 

client = ollama.Client()

model = "Car"

# prompt = f"Go forward 1 meter. Then perform a three-point turn. Then drive back to the starting position."

prompt = f"Do a U turn."

response = client.generate(model=model, prompt=prompt)

print("Response from Ollama:")
print(response.response)

