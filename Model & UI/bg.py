import streamlit as st
from back import BackgroundCSSGenerator  # Assuming you have the class in this file

def main():
    st.title("Streamlit App with Custom Background")

    # Path to the image you want to use as a background
    img1_path = r"C:\Users\praje\OneDrive\AppData\Desktop\project\UYIR\giphy.gif"  # Replace with your image path

    # Instantiate the BackgroundCSSGenerator with the image path
    bg_css_generator = BackgroundCSSGenerator(img1_path)

    # Generate the background CSS
    bg_css = bg_css_generator.generate_background_css()

    # Apply the background CSS
    st.markdown(bg_css, unsafe_allow_html=True)

    # Display other content
    st.write("This is a sample Streamlit app with a custom background image.")

if __name__ == "__main__":
    main()
