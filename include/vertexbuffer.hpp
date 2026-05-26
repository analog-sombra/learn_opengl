#ifndef __VERTEXBUFFER_CPP__
#define __VERTEXBUFFER_CPP__

class VertextBuffer{
private:
    unsigned int m_RendererID;

public:
    VertextBuffer(const void *data, unsigned int size);
    ~VertextBuffer();

    void Bind() const;
    void Unbind() const;
};

#endif // __VERTEXBUFFER_CPP__