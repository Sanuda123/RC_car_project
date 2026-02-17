import ollama 

client = ollama.Client()

model = "Car"

prompt = f"Perform a three-point turn"

response = client.generate(model=model, prompt=prompt)

print("Response from Ollama:")
print(response.response)

